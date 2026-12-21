/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0211fb68;

s32 func_02077978(u8 *arg0) {
    volatile s32 unk_00;
    s32 e1;
    s32 ok;
    s32 off;
    u8 *t;
    u8 st;

    st = arg0[0];
    if (st == 4) {
        return 1;
    }
    off = st * 0x114;
    ok  = 0;
    if ((s32) (&data_0211fb68)[off] > 0) {
        t   = (u8 *) ((u32) &data_0211fb68 + off);
        off = t[1];
        e1  = off;
        do {
            if ((*(u8 *) (arg0 + e1 + 1) & 1) != 1) {
                return 0;
            }
            if ((*(u8 *) (arg0 + (ok + off) + 1) & 2) != 2) {
                return 0;
            }
            ok++;
            e1++;
        } while (ok < t[0]);
    }
    return 1;
}
