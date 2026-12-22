/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_020fc5bc(s32 arg0, u8 *arg1, s32 arg2);
void func_02102cd0(s32 *arg0);

void func_020c3e54(u8 *arg0) {
    volatile s32 t0;
    volatile s32 t1;
    volatile s32 t2;
    s32 out[3];

    t0 = 0;
    func_020fc5bc(t0, arg0 + 544, 512);
    t1 = 0;
    func_020fc5bc(t1, arg0 + 32, 512);
    t2 = 0;
    func_020fc5bc(t2, arg0 + 1056, 76);
    *(s32 *) (arg0 + 1168) = 0;
    *(s32 *) (arg0 + 1164) = 0;
    *(u8 *) (arg0 + 1160)  = 0;
    *(s32 *) (arg0 + 1172) = 0;
    func_02102cd0(out);
    *(s32 *) (arg0 + 1104) = (out[0] << (out[1] + 12)) << (out[2] + 6);
}
