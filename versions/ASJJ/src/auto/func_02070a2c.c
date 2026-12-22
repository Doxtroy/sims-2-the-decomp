/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s32 v;
} W;
extern u8 data_0211f4b0;
extern s32 data_0213df5c;
void func_02016700(void *, void *);
s32 func_020f59a4(s32, s32, s32, s32);
void func_02017d90(void *, W);
void func_02056418(void *, W, s32);
void func_02056334(void *, W, s32);

void func_02070a2c(u8 *arg0) {
    s32 fr[8];
    s32 o;
    s32 y;
    s32 d;
    enum {
        KK = 0xa000
    } k;
    s32 g;
    s32 v;
    u16 h;
    s32 q;

    if (arg0[0xb4] != 0) {
        arg0[0xb4]          = 0;
        o                   = *(s32 *) (arg0 + 0xb0);
        *(s32 *) (o + 0x14) = (*(s32 *) (o + 0x14) & ~0xF000) | 0x1000;
        func_02016700(*(void **) (arg0 + 0xb0), &data_0211f4b0);
    }
    k     = KK;
    fr[0] = k;
    fr[3] = k;
    q     = (s32) (((long long) *(s32 *) (arg0 + 0x90) * k + 0x800) >> 12);
    y     = q + 0x800;
    fr[2] = k;
    fr[4] = k;
    fr[1] = func_020f59a4(y & -0x1000, k, 0x1000, y);
    func_02017d90(arg0, *(W *) &fr[1]);
    h = *(u16 *) (arg0 + 0xa);
    d = *(s32 *) (arg0 + 0xac);
    g = data_0213df5c;
    if (h == 0) {
        v     = *(s32 *) (*(s32 *) (d + 0x24) + 0x90);
        fr[5] = v;
        func_02056418((void *) (g + 0x2f78), *(W *) &fr[5], v);
    } else {
        v     = *(s32 *) (*(s32 *) (d + 0x28) + 0x90);
        fr[6] = v;
        func_02056334((void *) (g + 0x2f78), *(W *) &fr[6], 1);
    }
}
