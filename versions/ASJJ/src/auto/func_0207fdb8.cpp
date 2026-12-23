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
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
};

struct Game {
    u8 pad[0x47f8];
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

u32 func_02085f98(Mgr *);
Thing *func_020879f8(Mgr *, s32);
void func_0201dcd8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018ac4(void *);
void func_0208235c(Thing *, s32, s32);
void func_020872cc(Mgr *, Thing *);
void func_0207f924(O *o, s32 idx, s32 pay);

void func_0207fdb8(O *o) {
    u8 i;

    for (i = 0; i < 5; i++) {
        if (o->e[i].slot == 0x3f) {
            continue;
        }
        const Date *d = &data_0213df5c->date;
        Stamp now;
        now.Set(d);
        now.SetTime(d->hour, d->minute, d->second);
        if (now.t < o->slots[o->e[i].slot].time.t) {
            continue;
        }
        if (o->slots[o->e[i].slot].state == 5) {
            s32 cur;
            o->slots[o->e[i].slot].state = 2;
            o->slots[o->e[i].slot].room  = 0xd;
            o->slots[o->e[i].slot].time.Set(&data_0213df5c->date);
            o->slots[o->e[i].slot].time.SetTime(18, 0, 0);
            cur = data_0213e0a8->cur;
            if (cur == 0xd && o->slots[o->e[i].slot].thing == 0 && func_02085f98(data_0213e0a8) < data_0211fcf4[cur]) {
                Thing *t = func_020879f8(data_0213e0a8, o->slots[o->e[i].slot].id);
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
                func_0208235c(t, 0, -1);
                func_020872cc(data_0213e0a8, t);
            }
        } else {
            func_0207f924(o, i, 1);
        }
    }
}
}
