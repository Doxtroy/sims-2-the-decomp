/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}

    void Copy(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    s32 hour;
    s32 minute;
    s32 second;
};

extern "C" {
extern s32 data_021283b8[];
s32 func_020f57ac(s32, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_021283b8[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

struct Stamp {
    s32 t;
    void Set(const Date *date) {
        t = (DateToDays(date->year + 2000, date->month, date->day) - 1) * 86400 + 0x80000000;
    }
    void Trunc() {
        if (t < 0) {
            t -= func_020f57ac(t + 0x80000000, 86400);
        } else {
            t -= func_020f57ac(t, 86400);
        }
    }
    void Add(s32 d) {
        t += d;
    }
    void SetTime(s32 h, s32 m, s32 s) {
        Trunc();
        t += m * 60 + h * 3600 + s;
    }
};

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    u8 pad84[0xdc - 0x84];
    u8 dirty;
};

struct Slot {
    s32 f0;
    s32 room;
    s32 f8;
    s32 fc;
    s32 state;
    s32 f14;
    u16 id;
    u8 pad1a[6];
    Stamp time;
    Thing *thing;
    s32 f28;
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct O {
    Slot slots[57];
    u8 pad[0x9e0 - 57 * 0x2c];
    s32 next;
    Ent e[5];
};

struct Sched {
    s8 from;
    s8 to;
    u8 pad2[0x12];
};

struct Game {
    u8 pad[0x4200];
    u8 grp[0x47f0 - 0x41f8];
    Date date;
};

struct Mgr {
    u8 pad[0xf4];
    s32 cur;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
extern Game *data_0213df5c;
extern Mgr *data_0213e0a8;
extern u8 data_0211fcf4[];
extern s32 data_027e1124;
extern Sched data_02132404[];

s32 func_0204cbc0(s32, s32);
s32 func_0204c934(s32);
s32 func_020733e0(void *);
u32 func_02085f98(Mgr *);
Thing *func_020879f8(Mgr *, s32);
void func_0201dcd8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018ac4(void *);
void func_0208235c(Thing *, s32, s32);
void func_020872cc(Mgr *, Thing *);

void func_0207ed14(O *o) {
    u8 rnd = func_0204cbc0(0, 100);
    u8 cnt = 0;
    u8 i;
    u16 id;
    s16 n;
    s32 forced;
    u8 k;
    u8 lv;

    for (i = 0; i < 5; i++) {
        if (o->e[i].slot != 0x3f && o->slots[o->e[i].slot].state == 1) {
            cnt++;
        }
    }
    if (cnt >= 2) {
        return;
    }
    if (rnd >= 20) {
        return;
    }
    id     = func_0204cbc0(0, 0x38);
    n      = 30;
    forced = 0;
    if (o->next != 0x3f) {
        id     = o->next;
        forced = 1;
        if (o->slots[id].state != 0) {
            forced = 0;
        } else {
            o->next = 0x3f;
        }
    }
    while (o->slots[id].state != 0) {
        id = func_0204cbc0(0, 0x38);
        n--;
        if (n <= 0) {
            return;
        }
    }
    lv = func_020733e0(data_0213df5c->grp);
    if ((lv < data_02132404[id].from || lv > data_02132404[id].to) && func_0204c934(75) && !forced) {
        return;
    }
    for (k = 0; k < 5; k++) {
        if (o->e[k].slot == 0x3f) {
            s32 cur;
            const Date *d;
            o->slots[id].time.Set(&data_0213df5c->date);
            d = &data_0213df5c->date;
            o->slots[id].time.SetTime(d->hour, d->minute, d->second);
            o->slots[id].time.Add(0x7080);
            o->slots[id].state = 1;
            o->slots[id].room  = 0xd;
            o->e[k].kind       = 0x21;
            o->e[k].slot       = id;
            cur                = data_0213e0a8->cur;
            if (cur == 0xd && o->slots[o->e[k].slot].thing == 0 && func_02085f98(data_0213e0a8) < data_0211fcf4[cur]) {
                Thing *t = func_020879f8(data_0213e0a8, o->slots[o->e[k].slot].id);
                Vec3 p;
                if (t != 0) {
                    MsgA m;
                    func_0201dcd8(&m);
                    m.f1c = 0x1e;
                    m.f20 = 1;
                    func_020117e8(t, 0x46, &m, 0);
                    func_02011090(t, 0, 1, 1, 0);
                    func_02018ac4(&m);
                }
                p.x.v = data_027e1124;
                p.y.v = 0x199;
                p.z.v = data_027e1124;
                if (p != t->pos) {
                    t->pos.Copy(p);
                    t->dirty = 1;
                }
                func_0208235c(t, 0, 0);
                func_020872cc(data_0213e0a8, t);
            }
            return;
        }
    }
}
}
