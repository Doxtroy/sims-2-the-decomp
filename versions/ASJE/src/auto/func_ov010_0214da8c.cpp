/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {

typedef struct {
    u16 v;
} S16;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};
struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

extern void func_0203c7cc(s32, s32, s32, s32, s32);
extern void func_020512c0(s32, s32, s32, u8 *, s32);
extern void func_020519b4(s32);
extern void func_020519d8(s32, s32, s32);
extern void func_02051b08(S16);
extern u8 *func_020521e0(s32);
extern s32 func_020c481c(void);
extern void func_020d5880(s32);
extern void func_ov010_0214b104(u8 *, s32);
extern void func_ov010_0214b264(u8 *, u8 *, s32);
extern s32 func_0201661c(u8 *, void *, u16, s32);
extern s32 func_02051d18(s32, u8 *);
extern void func_02018554(s32, s32);
extern S16 data_ov010_021529d4;
extern u8 data_ov010_02152da0;
extern u8 data_ov010_02152da4;
extern u8 *data_02139d4c;
extern u8 *data_0213e2f4;
extern u8 data_ov010_02152b00[];
extern u16 data_ov010_02152af4[];
extern u8 data_ov010_02152a5c[];

static inline void Fade(s32 id) {
    func_02051b08(data_ov010_021529d4);
    func_020519d8(3, 0, -1);
    func_020519b4(0xc);
    func_0203c7cc(0, 0, 0, 0x20, 2);
    func_020512c0(0xa, 0x80, 2, func_020521e0(id), 1);
}

static inline void SetAnim(u8 *s, s32 a) {
    if (s[0x80] != a) {
        s[0x80] = a;
        s[0x82] = s[0x82] | 1;
        s[0x81] = 0;
    }
}

static inline u8 *Player(s32 idx) {
    u8 *t = *(u8 **) (data_0213e2f4 + 0x479c);
    if (idx < 0) {
        idx = func_020c481c();
    }
    return t + idx * 0x44;
}

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
} Touch;
extern Touch *data_0213d81c;

typedef struct {
    u8 pad[0x38];
    u8 *spr[8];
} Row;
static inline u8 *Slot(Row *r, u32 j) {
    return r->spr[j];
}

static inline void Hide(u8 *e, u32 i) {
    u8 *p            = e + i * 4;
    u8 *q            = *(u8 **) (p + 0x13c);
    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
    q                = *(u8 **) (*(u8 **) (p + 0x13c) + 0x74);
    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
}

/* Local play: only the key cancels. The touch test on the other path has no effect and leaves no code, but without a
   dead test there the compiler predicates `return 1` (movne/bne). Which field the original tested is unknown. */
static inline s32 Pressed(s32 idx) {
    s32 btn;
    if (data_ov010_02152da0 == 0) {
        if (!(*(u16 *) (data_02139d4c + 6) & 2)) {
            if (data_0213d81c->b4) {
                btn = 1;
            }
        } else {
            return 1;
        }
    }
    if (data_ov010_02152da0 != 0 && (*(s8 *) (Player(idx) + 0x232) == 4 || (*(u16 *) (Player(idx) + 0x220) & 2))) {
        return 1;
    }
    return 0;
}

void func_ov010_0214da8c(u8 *o) {
    u8 *spr;
    u8 sel;
    u8 cur;
    u32 me;
    s32 i0;
    s32 found;
    s32 j0;
    u8 *p0;
    u8 *q;
    u8 *pb;
    s32 m3;
    s32 n3;
    u32 k3;
    u8 *r3;
    s32 i3;
    s32 m5;
    s32 n5;
    s32 m6;
    s32 n6;
    u8 *r6;
    u32 a7;
    u32 b7;
    u8 *e7;
    s32 n7;
    s32 m7;
    u8 *r7;
    s32 j7;
    u8 *p7;
    s32 i8;
    u8 *e8;
    s32 nx;
    u8 *e4;
    s32 n4;
    u8 buf[20];

    spr = *(u8 **) (o + 0x1b4);
    cur = o[0x1e6];
    sel = spr[0x9c];
    me  = (o[0x1ea] & 1) ? 0 : cur;
    switch (*(u32 *) (o + 0xc)) {
        case 1:
        case 9:
            break;
        case 0:
            p0 = o;
            for (i0 = 0; i0 < 6; i0++) {
                found = 0;
                if (!(p0[0x58] & 1)) {
                    for (j0 = 0; j0 < 4; j0++) {
                        if (Slot((Row *) p0, j0)[0x80] == 0) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (found) {
                    break;
                }
                p0 += 0x2c;
            }
            if (i0 < 6) {
                *(u32 *) (o + 0xc) = 1;
                break;
            }
            *(u32 *) (o + 0xc) = 3;
            Fade(0x6d0);
            sel           = spr[0x9c];
            q             = o + 0x15b;
            q[cur * 0x28] = q[cur * 0x28] | 0x10;
            break;
        case 2:
            func_ov010_0214b104(o, sel);
            if (*(s32 *) (o + 0x1c) == 6) {
                *(u32 *) (spr + 4) = *(u32 *) (spr + 4) & ~1;
                o[0x1ea]           = o[0x1ea] | 4;
                *(u32 *) (o + 0xc) = 0;
            } else {
                spr[0x9d]          = sel;
                *(u32 *) (o + 0xc) = 3;
                Fade(0x6d0);
                sel = spr[0x9c];
                if (!(o[0x1ea] & 0x20) && data_ov010_02152da4 == 0 && o[0x1e7] == 0 && data_ov010_02152da0 == 0) {
                    *(s32 *) (o + 0x1c) = 2;
                    *(s32 *) (o + 8)    = 0xd;
                    o[0x1e8]            = 2;
                    o[0x1ea]            = o[0x1ea] | 0x20;
                }
            }
            func_020d5880(0x159);
            break;
        case 3:
            if (Pressed(cur)) {
                m3 = cur * 0x28;
                if (!((o + m3)[0x15b] & 0x10)) {
                    sel                = spr[0x9d];
                    n3                 = sel * 0x2c;
                    *(u32 *) (o + 0xc) = 1;
                    q                  = o + 0x57;
                    q[n3]              = q[n3] - 1;
                    k3                 = q[n3];
                    r3                 = o + 0x38 + n3;
                    q                  = ((u8 **) r3)[k3];
                    *(u32 *) (q + 4)   = *(u32 *) (q + 4) & ~1;
                    q                  = o + 0x53 + n3;
                    q[cur]             = q[cur] - 1;
                    q                  = o + 0x15a;
                    q[m3]              = q[m3] - 1;
                    func_020519d8(3, 0xc, 0);
                    for (i3 = 0; i3 < 3; i3++) {
                        func_02018554(*(s32 *) (o + 0x138), func_02051d18(o[0x15a], buf));
                        o += 0x28;
                    }
                    ((u8 **) r3)[k3][0x80] = 0;
                    Fade(0x6cf);
                    func_020d5880(0x160);
                }
            }
            break;
        case 4:
            e4                         = o + cur * 0x28;
            n4                         = ((u32) (e4[0x159] << 24)) >> 28;
            spr[0xa0]                  = e4[n4 + 0x154];
            ((Vec2 *) (spr + 0x50))->x = Fx32((data_ov010_02152b00[(u32) (n4 + 6)] + 8) << 12);
            ((Vec2 *) (spr + 0x50))->y = Fx32(0x80000);
            *(u32 *) (o + 0xc)         = 9;
            SetAnim(spr, 1);
            func_0201661c(spr, data_ov010_02152a5c, data_ov010_02152af4[1], 0);
            *(u32 *) (spr + 0x10) = *(u32 *) (spr + 0x10) | 0x20000000;
            *(u32 *) (spr + 4)    = *(u32 *) (spr + 4) | 1;
            break;
        case 5:
            m5 = cur * 0x28;
            n5 = ((u32) ((o + m5)[0x159] << 24)) >> 28;
            if (Pressed(cur)) {
                *(u32 *) (o + 0xc) = 3;
                func_0201661c(spr, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
                *(u32 *) (spr + 0x10) = *(u32 *) (spr + 0x10) | 0x20000000;
                SetAnim(spr, 0xb);
                if (data_ov010_02152da0 == 0 || me == func_020c481c()) {
                    q                = *(u8 **) (o + m5 + n5 * 4 + 0x13c);
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) | 1;
                }
                if (data_ov010_02152da0 != 0 && me != func_020c481c()) {
                    *(u32 *) (spr + 4) = *(u32 *) (spr + 4) & ~1;
                }
                func_020d5880(0x160);
                Fade(0x6d0);
            }
            break;
        case 6:
            m6        = cur * 0x28;
            n6        = ((u32) ((o + m6)[0x159] << 24)) >> 28;
            spr[0x9e] = sel;
            SetAnim(spr, 2);
            func_0201661c(spr, data_ov010_02152a5c, data_ov010_02152af4[2], 0);
            r6                 = o + 0x13c + m6;
            q                  = ((u8 **) r6)[n6];
            *(u32 *) (q + 4)   = *(u32 *) (q + 4) & ~1;
            q                  = *(u8 **) (((u8 **) r6)[n6] + 0x74);
            *(u32 *) (q + 4)   = *(u32 *) (q + 4) & ~1;
            *(u32 *) (o + 0xc) = 9;
            func_020d5880(0x159);
            break;
        case 7:
            b7 = o[0x1e5];
            a7 = o[0x1e4];
            if (a7 < b7) {
                e7                           = o + cur * 0x28;
                (*(u8 **) (o + 0x1b0))[0x9c] = cur;
                (*(u8 **) (o + 0x1b0))[0x9f] = ((u32) (e7[0x159] << 24)) >> 28;
                SetAnim(*(u8 **) (o + 0x1b0), 2);
                *(u32 *) (*(u8 **) (o + 0x1b0) + 4) = *(u32 *) (*(u8 **) (o + 0x1b0) + 4) | 0x10;
                *(u32 *) (o + 0xc)                  = 9;
                break;
            }
            m7 = cur * 0x28;
            n7 = ((u32) ((o + m7)[0x159] << 24)) >> 28;
            if (a7 < b7) {
                q        = o + 0x154 + m7;
                pb       = q + n7;
                q[n7]    = (*(u8 **) (o + 0x1c4))[a7];
                o[0x1e4] = o[0x1e4] + 1;
            } else {
                q     = o + 0x154 + m7;
                q[n7] = 0xff;
                pb    = q + n7;
            }
            r7 = o + 0x13c + m7;
            func_ov010_0214b264(o, ((u8 **) r7)[n7], *pb);
            if ((data_ov010_02152da0 != 0 && cur != func_020c481c()) || (o[m7 + 0x15b] & 1)) {
                q                = ((u8 **) r7)[n7];
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                q                = *(u8 **) (((u8 **) r7)[n7] + 0x74);
                *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            }
            p7 = o + m7;
            j7 = 0;
            do {
                if (p7[0x154] != 0xff) {
                    break;
                }
                j7 = j7 + 1;
                p7 = p7 + 1;
            } while (j7 < 5);
            if (j7 >= 5) {
                q     = o + 0x15b;
                q[m7] = q[m7] | 4;
            }
            if ((*(u8 **) (o + 0x1b0))[0xa0] == 1 && !(o[m7 + 0x15b] & 4)) {
                sel                          = spr[0x9c];
                *(u32 *) (o + 0xc)           = 3;
                (*(u8 **) (o + 0x1b0))[0xa0] = 0;
            } else {
                *(u32 *) (o + 0xc) = 8;
            }
            break;
        case 8:
            e8 = o + cur * 0x28;
            for (i8 = 0; i8 < 5; i8++) {
                if ((o[0x1ea] & 1) && !(e8[0x15b] & 1)) {
                    Hide(e8, i8);
                }
            }
            nx = cur + 1;
            if (nx > 2) {
                nx = 0;
            }
            o[0x1ea]           = o[0x1ea] | 2;
            o[0x1e6]           = nx;
            *(u32 *) (o + 0xc) = 0;
            Fade(0x6cf);
            *(u32 *) (spr + 4) = *(u32 *) (spr + 4) & ~1;
            break;
    }
    if (sel != spr[0x9c]) {
        spr[0x9c] = sel;
        func_020d5880(0x161);
    }
}
}
