/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0000;
extern u8 *data_0213e0a8;
extern u16 data_0212429c[];
extern s32 data_02139a84;

void func_02019ccc(void *p);
void func_0201c9f0(void *p);
void func_020269fc(void *p);
void func_02026c30(void *p);
void func_02028774(void *p);
void func_0201d10c(void *p);
void func_020117e8(void *obj, s32 kind, void *buf, s32 zero);
u32 func_0204ca7c(u32 n);
void func_02018ac4(void *p);
void func_0205892c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_01ffaf60(void *p, s32 a, s32 b);
void func_01ffabc8(void *p, s32 a, s32 b);

typedef struct {
    void *vt;
    u8 *p4;
    s32 n8;
    s32 nc;
    u8 arr[1];
} Ctx;

void func_0208b280(Ctx *c);
void func_0208b244(Ctx *c);
void func_0208b1c8(Ctx *c);
s32 func_0208b3e8(Ctx *c, s32 i);

typedef struct {
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 bA[0x30];
    u8 bB[0x34];
    u8 bC[0x1c];
    u8 bD[0x28];
    u8 bE[0x3c];
    u8 bF[0x48];
} Fr;

s32 func_02090858(Ctx *c, s32 i) {
    Fr f;
    u8 *obj;
    s32 *v;
    s32 t0, t1, t2;
    s32 j;

    switch (c->arr[i]) {
        case 0x20:
            if (*(s32 *) (c->p4 + 0x134) == 0) {
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                *(u8 **) (*(u8 **) (data_0213e0a8 + 0xf8) + 0x134) = c->p4;
                *(u8 **) (c->p4 + 0x134)                           = *(u8 **) (data_0213e0a8 + 0xf8);
                obj                                                = *(u8 **) (data_0213e0a8 + 0xf8);
                func_02019ccc(f.bA);
                func_0201c9f0(f.bB);
                func_020269fc(f.bF);
                func_02026c30(f.bC);
                func_02028774(f.bD);
                func_0201d10c(f.bE);
                *(s32 *) (f.bC + 0x10) = 0;
                func_020117e8(obj, 0x26, f.bC, 0);
                *(u16 *) (f.bD + 0x10) = 0x2b;
                func_020117e8(obj, 0x2d, f.bD, 0);
                *(u16 *) (f.bF + 0x1c) = 0;
                *(u16 *) (f.bF + 0x30) = 0xac;
                *(u16 *) (f.bF + 0x32) = 0xad;
                *(s32 *) (f.bF + 0x24) = 5;
                func_020117e8(obj, 8, f.bF, 0);
                *(u16 *) (f.bD + 0x10) = data_0212429c[func_0204ca7c(2)];
                func_020117e8(obj, 0x2d, f.bD, 0);
                *(u16 *) (f.bE + 0x30) = 0x52;
                func_020117e8(obj, 3, f.bE, 0);
                v                      = (s32 *) (c->p4 + 0x78);
                t0                     = v[0];
                f.v1[0]                = t0;
                *(s32 *) (f.bA + 0x10) = t0;
                t1                     = v[1];
                f.v1[1]                = t1;
                *(s32 *) (f.bA + 0x14) = t1;
                t2                     = v[2];
                f.v1[2]                = t2;
                *(s32 *) (f.bA + 0x18) = t2;
                func_020117e8(obj, 0x10, f.bA, 0);
                v                      = (s32 *) (c->p4 + 0x78);
                t0                     = v[0];
                f.v2[0]                = t0;
                *(s32 *) (f.bB + 0x10) = t0;
                t1                     = v[1];
                f.v2[1]                = t1;
                *(s32 *) (f.bB + 0x14) = t1;
                t2                     = v[2];
                f.v2[2]                = t2;
                *(s32 *) (f.bB + 0x18) = t2;
                func_020117e8(obj, 0x1b, f.bB, 0);
                func_0208b280(c);
                for (j = c->n8; j > c->nc; j--) {
                    c->arr[j] = c->arr[(u32) (j - 1)];
                }
                c->arr[c->nc] = 0xc;
                c->nc++;
                c->n8++;
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_02018ac4(f.bE);
                func_02018ac4(f.bD);
                func_02018ac4(f.bC);
                func_02018ac4(f.bF);
                func_02018ac4(f.bB);
                func_02018ac4(f.bA);
                return 5;
            } else {
                func_0205892c(data_02139a84, 0xa1a, -1, 0, 0, 1);
                return 0;
            }
        case 0xc:
            if (func_01ffaf60(*(u8 **) (data_0213e0a8 + 0xf8) + 0xe0, 8, 0) == 0) {
                return 0;
            }
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_01ffabc8(*(u8 **) (data_0213e0a8 + 0xf8) + 0xe0, 8, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_0208b244(c);
            func_0208b1c8(c);
            return 6;
        default:
            return func_0208b3e8(c, i);
    }
}
