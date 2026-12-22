/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0000;
extern u8 *data_0213e440;
extern u16 data_02124634[];
extern s32 data_02139e64;

void func_02019cdc(void *p);
void func_0201c990(void *p);
void func_0202693c(void *p);
void func_02026b70(void *p);
void func_020286c4(void *p);
void func_0201d0ac(void *p);
void func_020117e8(void *obj, s32 kind, void *buf, s32 zero);
u32 func_0204c9f8(u32 n);
void func_02018acc(void *p);
void func_020586a4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_01ffaf60(void *p, s32 a, s32 b);
void func_01ffabc8(void *p, s32 a, s32 b);

typedef struct {
    void *vt;
    u8 *p4;
    s32 n8;
    s32 nc;
    u8 arr[1];
} Ctx;

void func_0208b31c(Ctx *c);
void func_0208b2e0(Ctx *c);
void func_0208b264(Ctx *c);
s32 func_0208b484(Ctx *c, s32 i);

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

s32 func_020908c0(Ctx *c, s32 i) {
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
                *(u8 **) (*(u8 **) (data_0213e440 + 0xf8) + 0x134) = c->p4;
                *(u8 **) (c->p4 + 0x134)                           = *(u8 **) (data_0213e440 + 0xf8);
                obj                                                = *(u8 **) (data_0213e440 + 0xf8);
                func_02019cdc(f.bA);
                func_0201c990(f.bB);
                func_0202693c(f.bF);
                func_02026b70(f.bC);
                func_020286c4(f.bD);
                func_0201d0ac(f.bE);
                *(s32 *) (f.bC + 0x10) = 0;
                func_020117e8(obj, 0x26, f.bC, 0);
                *(u16 *) (f.bD + 0x10) = 0x2b;
                func_020117e8(obj, 0x2d, f.bD, 0);
                *(u16 *) (f.bF + 0x1c) = 0;
                *(u16 *) (f.bF + 0x30) = 0xac;
                *(u16 *) (f.bF + 0x32) = 0xad;
                *(s32 *) (f.bF + 0x24) = 5;
                func_020117e8(obj, 8, f.bF, 0);
                *(u16 *) (f.bD + 0x10) = data_02124634[func_0204c9f8(2)];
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
                func_0208b31c(c);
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
                func_02018acc(f.bE);
                func_02018acc(f.bD);
                func_02018acc(f.bC);
                func_02018acc(f.bF);
                func_02018acc(f.bB);
                func_02018acc(f.bA);
                return 5;
            } else {
                func_020586a4(data_02139e64, 0xa1a, -1, 0, 0, 1);
                return 0;
            }
        case 0xc:
            if (func_01ffaf60(*(u8 **) (data_0213e440 + 0xf8) + 0xe0, 8, 0) == 0) {
                return 0;
            }
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_01ffabc8(*(u8 **) (data_0213e440 + 0xf8) + 0xe0, 8, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_0208b2e0(c);
            func_0208b264(c);
            return 6;
        default:
            return func_0208b484(c, i);
    }
}
