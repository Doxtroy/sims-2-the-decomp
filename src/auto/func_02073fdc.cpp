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
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Thing {
    virtual void f0();
    virtual void f1();
    u8 pad[0x78 - 4];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Hit {
    u8 pad[0x24];
    u8 f24[4];
};

struct QueryV {
    virtual s32 f0(void *);
};

struct Query {
    void *vt;
    Vec3 pos;
    s16 f10;
    u8 f12;
    s8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    Fx32 range;
};

struct World;

struct Pair {
    u8 id;
    u8 used;
};

struct Slot {
    s32 f0;
    s32 id;
    u8 pad8[8];
    s32 state;
    u8 pad14[6];
    u8 kind;
    u8 pad1b[0x2c - 0x1b];
};

struct Slots {
    Slot arr[57];
};

struct G {
    u8 pad[0x21dc];
    Slots slots;
};

extern "C" {
extern G *data_0213e434;
extern World *data_0213e580;
s32 func_0204c928(s32);
void func_020743a0(Pair *, s32, s32);
s32 func_0209b380(World *, s32);
s32 func_0204cbb4(s32, s32);
void *func_0209b3e0(World *, s32, u8);
void func_0209b190(void *, Vec3 *);
void *func_0204688c(s32, s32, s32);
Thing *func_02014c30(void *, s32);
void func_020873e4(World *, Thing *);
Hit *func_02086e18(World *, Thing *, s32, s32, Fx32, s32, s32);
void func_0200c5d8(Query *);
void *func_0200b8ac(void *);

void func_02073fdc(Pair *a, s32 id) {
    u8 i;
    u8 k;
    s32 n;
    u32 last;

    for (i = 0; i < 57; i++) {
        Slot *s   = &data_0213e434->slots.arr[i];
        s32 state = s->state;
        if (s->kind == 4 && (state == 1 || state == 2 || state == 3 || state == 5 || state == 10)) {
            if (func_0204c928(5) != 0) {
                func_020743a0(a, data_0213e434->slots.arr[i].id, 1);
            }
        }
    }
    n = func_0209b380(data_0213e580, 0xb);
    if (n <= 0) {
        return;
    }
    last = n - 1;
    for (k = 0; k < 30; k++) {
        if (a[k].used != 0 && id == a[k].id) {
            Vec3 v;
            void *q;
            s32 tries;
            Thing *t;
            s32 placed;

            q     = func_0209b3e0(data_0213e580, 0xb, func_0204cbb4(0, last));
            v.x.v = 0;
            v.y.v = 0;
            v.z.v = 0;
            t     = (Thing *) func_0204688c(0x214, 3, 4);
            if (t != 0) {
                t = func_02014c30(t, 0x101);
            }
            placed = 0;
            for (tries = 5; tries > 0; tries--) {
                Hit *hit;
                func_0209b190(q, &v);
                t->SetPos(v);
                func_020873e4(data_0213e580, t);
                hit = func_02086e18(data_0213e580, t, -1, -1, 0x384000, -1, 1);
                if (hit != 0) {
                    Query m;
                    void *r;
                    func_0200c5d8(&m);
                    m.pos   = v;
                    m.f14   = 0;
                    m.f12   = 1;
                    m.range = 0x4000;
                    r       = func_0200b8ac(hit->f24);
                    if (r != 0 && ((QueryV *) &m)->f0(r) == 0) {
                        placed = 1;
                        break;
                    }
                } else {
                    placed = 1;
                    break;
                }
            }
            if (tries == 0 && placed == 0) {
                if (t != 0) {
                    t->f1();
                }
            }
        }
    }
}
}
