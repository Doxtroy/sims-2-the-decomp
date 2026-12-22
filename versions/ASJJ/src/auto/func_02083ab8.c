/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_02121910[];
extern s32 data_02121904[];
extern s32 data_0211f634[];
extern s32 data_0213df5c;

void func_02083ab8(u8 *arg0, s32 arg1) {
    s32 cnt;
    s32 n;
    s32 *q;
    s32 v;
    volatile s32 sp0;
    volatile s32 sp4;

    if (arg1 != data_02121910[*(s32 *) (arg0 + 0x58)]) {
        return;
    }
    if (*(s32 *) (arg0 + 0x5c) >= 3) {
        return;
    }
    *(s32 *) (arg0 + 0x60) = *(s32 *) (arg0 + 0x60) + 1;
    n                      = *(s32 *) (arg0 + 0x5c);
    cnt                    = *(s32 *) (arg0 + 0x60);
    if (cnt <= data_02121904[n]) {
        return;
    }
    *(s32 *) (arg0 + 0x5c) = *(s32 *) (arg0 + 0x5c) + 1;
    *(s32 *) (arg0 + 0x60) = 0;
    q                      = (s32 *) ((u8 *) data_0213df5c + 0x216c);
    v                      = q[2] + 1;
    if (v >= 4) {
        return;
    }
    q[2] = v;
    v    = data_0211f634[q[2]] << 12;
    sp0  = v;
    sp4  = v;
    q[1] = v;
}
