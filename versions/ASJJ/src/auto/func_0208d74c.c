/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

typedef struct {
    u8 unk_00[0x28];
    u16 slot[6];
} G;

void func_02083c28(u8 *a, s32 i);
void func_0208b2c0(u8 *a, s32 b);
void func_0201d10c(u8 *a);
void func_02019ccc(u8 *a);
void func_020269fc(u8 *a);
void func_0201c9f0(u8 *a);
void func_0202755c(u8 *a);
void func_02019674(u8 *a);
void func_0201cc1c(u8 *a);
u8 *func_020468a0(s32 size, s32 b, s32 c);
u8 *func_02014c28(u8 *a, s32 b);
void func_020117e8(u8 *ctx, s32 id, u8 *obj, s32 owner);
u8 *func_02014ea4(u8 *a, u8 *b);
void func_02018ac4(u8 *a);
void func_0204811c();

extern G *data_0213df5c;
extern u8 *data_0213e0a8;
extern u8 *data_02139a84;
extern s32 data_027e0000;

typedef struct {
    u8 unk_00[0x10];
    u16 slot[6];
    u8 unk_1c[0x214c - 0x1c];
    s32 count;
} Bag;
s32 func_02083be4(Bag *a, s32 b);

static inline void Remove(u8 *s, u16 id) {
    s32 i;

    for (i = 0; i < *(s32 *) (s + 0x2164); i++) {
        if (data_0213df5c->slot[i] == id) {
            func_02083c28((u8 *) data_0213df5c + 0x18, i);
            break;
        }
    }
}

static inline s32 Has(Bag *g, s32 id) {
    return func_02083be4(g, id) != 6;
}

s32 func_0208d74c(u8 *arg0, s32 arg1) {
    u8 fr[0x1a4];
    struct {
        u8 lo[0x10];
        Msg msg;
    } L;
    u8 *obj;
    u8 *no;
    u8 *p1;
    u8 *m;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 k;
    s32 x;
    s32 y;
    s32 z;
    s32 b;
    s32 eq;
    s32 z0;

    switch (arg0[arg1 + 0x10]) {
        case 0x28: {
            u8 *s = (u8 *) data_0213df5c;
            s32 i;
            s32 n = *(s32 *) (s + 0x2164);
            for (i = 0; i < n; i++) {
                if (data_0213df5c->slot[i] == 0x131) {
                    func_02083c28((u8 *) data_0213df5c + 0x18, i);
                    break;
                }
            }
        }
            if (!Has((Bag *) ((u8 *) data_0213df5c + 0x18), 0x131)) {
                func_0208b2c0(arg0, 0x28);
            }
            obj = *(u8 **) (data_0213e0a8 + 0xf8);
            func_0201d10c(fr + 0x44);
            func_02019ccc(fr + 0x80);
            func_020269fc(fr + 0x15c);
            func_0201c9f0(fr + 0xb0);
            func_0202755c(fr + 0xe4);
            func_02019674(fr + 0x11c);
            func_0201cc1c(fr + 0x134);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            no = func_020468a0(0x214, 3, 4);
            if (no != 0) {
                no = func_02014c28(no, 0x32);
            }
            *(s32 *) (no + 4) &= ~1;
            *(u8 **) (fr + 0x12c) = no;
            func_020117e8(obj, 0x1e, fr + 0x11c, 0);
            *(u16 *) (fr + 0x74) = 0x30;
            func_020117e8(obj, 3, fr + 0x44, 0);
            *(u16 *) (fr + 0x18c) = 0x2f;
            *(u16 *) (fr + 0x178) = 0;
            *(s32 *) (fr + 0x188) = 0;
            func_020117e8(obj, 8, fr + 0x15c, 0);
            *(u8 *) (fr + 0x14c)  = 1;
            *(s32 *) (fr + 0x148) = 1;
            *(u8 **) (fr + 0x144) = no;
            func_020117e8(obj, 0x36, fr + 0x134, 0);
            *(u16 *) (fr + 0x74) = 0x2e;
            func_020117e8(obj, 3, fr + 0x44, 0);
            *(s32 *) (fr + 0xf4) = 0x15;
            *(s32 *) (fr + 0xf8) = 1;
            func_020117e8(obj, 0x37, fr + 0xe4, 0);
            p1                    = *(u8 **) (arg0 + 4);
            z0                    = 0;
            m                     = p1 + 0x78;
            v0                    = *(s32 *) (p1 + 0x78);
            *(s32 *) (fr + 0x0)   = v0;
            *(s32 *) (fr + 0x90)  = v0;
            v1                    = *(s32 *) (m + 4);
            *(s32 *) (fr + 0x4)   = v1;
            *(s32 *) (fr + 0x94)  = v1;
            v2                    = *(s32 *) (m + 8);
            *(s32 *) (fr + 0x8)   = v2;
            *(s32 *) (fr + 0x98)  = v2;
            *(u8 *) (fr + 0xa4)   = z0;
            k                     = 0x199;
            *(s32 *) (L.lo + 0x4) = k;
            *(s32 *) (fr + 0xc)   = k;
            y                     = *(s32 *) (obj + 0x88) + k;
            *(s32 *) (L.lo + 0x0) = y;
            x                     = *(s32 *) (obj + 0x84);
            *(s32 *) (fr + 0x40)  = x;
            *(s32 *) (fr + 0x1c)  = x;
            *(s32 *) (fr + 0x150) = x;
            *(s32 *) (fr + 0x20)  = y;
            *(s32 *) (fr + 0x154) = y;
            z                     = *(s32 *) (obj + 0x8c);
            *(s32 *) (fr + 0x24)  = z;
            *(s32 *) (fr + 0x158) = z;
            eq                    = z0;
            b                     = x;
            *(s32 *) (fr + 0x28)  = b;
            if (*(s32 *) (fr + 0x150) == b) {
                b                    = *(s32 *) (obj + 0x88);
                *(s32 *) (fr + 0x2c) = b;
                if (*(s32 *) (fr + 0x154) == b) {
                    eq = 1;
                }
            }
            if (eq != 0) {
                b                    = *(s32 *) (obj + 0x8c);
                *(s32 *) (fr + 0x30) = b;
                if (*(s32 *) (fr + 0x158) == b) {
                    z0 = 1;
                }
            }
            if (z0 == 0) {
                b                     = *(s32 *) (fr + 0x150);
                *(s32 *) (fr + 0x34)  = b;
                *(s32 *) (obj + 0x84) = b;
                b                     = *(s32 *) (fr + 0x154);
                *(s32 *) (fr + 0x38)  = b;
                *(s32 *) (obj + 0x88) = b;
                b                     = *(s32 *) (fr + 0x158);
                *(s32 *) (fr + 0x3c)  = b;
                *(s32 *) (obj + 0x8c) = b;
                *(u8 *) (obj + 0xdc)  = 1;
            }
            func_020117e8(obj, 0x10, fr + 0x80, 0);
            p1                    = func_02014ea4(*(u8 **) (arg0 + 4), obj + 0x78);
            v0                    = *(s32 *) (p1 + 4);
            *(s32 *) (fr + 0x10)  = v0;
            *(s32 *) (fr + 0xc0)  = v0;
            v1                    = *(s32 *) (p1 + 8);
            *(s32 *) (fr + 0x14)  = v1;
            *(s32 *) (fr + 0xc4)  = v1;
            v2                    = *(s32 *) (p1 + 0xc);
            *(u8 *) (fr + 0xde)   = 1;
            *(s32 *) (fr + 0x18)  = v2;
            *(s32 *) (fr + 0xc8)  = v2;
            k                     = 0x1000;
            *(s32 *) (L.lo + 0x8) = k;
            *(s32 *) (L.lo + 0xc) = k;
            *(s32 *) (fr + 0xd4)  = k;
            func_020117e8(obj, 0x1b, fr + 0xb0, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018ac4(fr + 0x134);
            func_02018ac4(fr + 0x11c);
            func_02018ac4(fr + 0xe4);
            func_02018ac4(fr + 0xb0);
            func_02018ac4(fr + 0x15c);
            func_02018ac4(fr + 0x80);
            func_02018ac4(fr + 0x44);
            return 6;
        case 0x5d:
            L.msg.s.f0   = 0;
            L.msg.s.f1   = 0;
            L.msg.s.c    = 0x3f;
            L.msg.s.w    = 0x58;
            L.msg.s.f2   = 0;
            L.msg.s.type = 0xbc;
            L.msg.s.a    = 0;
            L.msg.s.b    = 0;
            func_0204811c(data_02139a84, 0xe, 1, *(u8 **) (data_0213e0a8 + 0xf8), L.msg.w[0], L.msg.w[1]);
            return 6;
        default:
            return 0;
    }
}
