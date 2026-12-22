/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_01ffc2ec(void *a, void *b, s32 c, s32 d);

void func_0200cbc8(void *arg0, void *arg1, void *arg2) {
    s32 sp[27];
    u8 *a1;
    u8 *a2;
    s32 r1;
    s32 r3;
    s32 r2;
    s32 ip;
    s32 lr;
    s32 r5;
    s32 r4;

    a1     = (u8 *) arg1;
    a2     = (u8 *) arg2;
    r5     = *(s32 *) (a2 + 0xC);
    sp[5]  = r5;
    r4     = *(s32 *) (a2 + 0x8);
    sp[6]  = r4;
    ip     = *(s32 *) (a2 + 0x4);
    sp[7]  = ip;
    r3     = *(s32 *) (a1 + 0x4);
    lr     = r3 - ip;
    sp[14] = lr;
    r3     = *(s32 *) (a1 + 0x8);
    ip     = r3 - r4;
    sp[15] = ip;
    r1     = *(s32 *) (a1 + 0xC);
    r3     = r1 - r5;
    sp[16] = r3;
    r1     = *(s32 *) (a2 + 0x18);
    sp[1]  = r1;
    if (ip > r1) {
        sp[8]  = lr;
        sp[17] = lr;
        sp[9]  = ip;
        sp[18] = ip;
        sp[10] = r3;
        sp[19] = r3;
        r3     = *(s32 *) (a2 + 0x18);
        r2     = ip - r3;
        sp[2]  = r3;
        sp[18] = r2;
        func_01ffc2ec(arg0, (void *) &sp[17], r2, r3);
        return;
    }
    r1    = *(s32 *) (a2 + 0x18);
    r1    = -r1;
    sp[0] = r1;
    sp[3] = r1;
    if (ip < r1) {
        sp[11] = lr;
        sp[20] = lr;
        sp[12] = ip;
        sp[21] = ip;
        sp[13] = r3;
        sp[22] = r3;
        r3     = *(s32 *) (a2 + 0x18);
        r2     = ip + r3;
        sp[4]  = r3;
        sp[21] = r2;
        func_01ffc2ec(arg0, (void *) &sp[20], r2, r3);
        return;
    }
    sp[23] = -lr;
    sp[24] = 0;
    sp[25] = -r3;
    func_01ffc2ec(arg0, (void *) &sp[23], -r3, 0);
}
