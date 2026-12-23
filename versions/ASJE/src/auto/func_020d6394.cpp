/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator<<(s32 n) const {
        return Fx32(v << n);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Ent {
    s32 p;
    u8 vol;
    u8 unk_05;
    u8 vol2;
    u8 pan;
    u16 id;
    u8 ch;
    u8 b0 : 1;
    u8 state : 6;
    u8 is3d : 1;
    u8 unk_0C[0x38 - 0xc];
    Vec3 pos;
};

struct G {
    u8 unk_00[0x61c];
    Vec3 listener;
    u8 unk_628[0x665 - 0x628];
    u8 vol;
};

struct Hw {
    u8 unk_00[0xc];
    s16 l;
    s16 r;
    u8 unk_10[8];
};

static inline s64 Sq(s32 a) {
    return (s64) a * a;
}

extern "C" {
extern Ent data_021427b4[];
extern G data_02142708;
extern Vec3 data_02142d30;
extern Hw data_02142408[];
Fx32 func_01ffc4fc(const Vec3 *a, const Vec3 *b);
void func_020fd5f8(s32);
void func_020fd11c(s32, s32, s32);
void func_020fd0f0(s32, s32);

/* Updates the volume and panning of one playing sound; 3D sounds use the distance and side of the listener. */
void func_020d6394(s32 h) {
    Ent *e = &data_021427b4[h & 0xff];
    s32 vol;
    s32 pan;
    if (h == -1) {
        return;
    }
    if (e->p == 0) {
        return;
    }
    if (e->state != 0) {
        return;
    }
    if (e->is3d) {
        Vec3 d                       = e->pos - data_02142708.listener;
        s64 sq                       = Sq(d.x.v) + Sq(d.y.v) + Sq(d.z.v);
        *(volatile u16 *) 0x040002B0 = 1;
        *(volatile s64 *) 0x040002B8 = sq;
        vol                          = data_02142708.vol * (e->vol * e->vol2);
        s32 n                        = (func_01ffc4fc(&d, &data_02142d30) << 7).v;
        while (*(volatile u16 *) 0x040002B0 & 0x8000) {
        }
        s32 dist = *(volatile s32 *) 0x040002B4;
        if (dist >= 0x64000) {
            pan = 0;
        } else if (dist == 0) {
            *(volatile u16 *) 0x04000280 = 0;
            *(volatile s32 *) 0x04000290 = n;
            *(volatile u64 *) 0x04000298 = 1;
        } else {
            *(volatile u16 *) 0x04000280 = 0;
            *(volatile s32 *) 0x04000290 = n;
            *(volatile u64 *) 0x04000298 = (u32) dist;
        }
        if (dist >= 0x55000) {
            vol = 0;
        } else if (dist > 0x19000) {
            s32 fade = dist - 0x19000;
            fade     = fade * 128 / 60;
            vol -= fade;
            if (vol < 0) {
                vol = 0;
            }
        }
        if (dist < 0x64000) {
            s32 q;
            while (*(volatile u16 *) 0x04000280 & 0x8000) {
            }
            q = *(volatile s32 *) 0x040002A0;
            if (dist < 0xa000) {
                pan = dist * q / 0xa000;
            } else {
                pan = (0x64000 - dist) * q / 0x5a000;
            }
            pan = pan * 200 >> 8;
            if (pan < -128) {
                pan = -128;
            } else if (pan > 128) {
                pan = 128;
            }
        }
        pan += 128;
    } else {
        vol = data_02142708.vol * (e->vol * e->vol2);
        pan = e->pan << 2;
    }
    if (e->b0 == 1) {
        pan = pan * 127 >> 8;
        func_020fd5f8(2);
        func_020fd11c(1 << e->ch, vol >> 12, 0);
        func_020fd0f0(1 << e->ch, pan);
    } else {
        Hw *hw = &data_02142408[e->ch];
        hw->l  = vol * (256 - pan) >> 12;
        hw->r  = vol * pan >> 12;
    }
}
}
