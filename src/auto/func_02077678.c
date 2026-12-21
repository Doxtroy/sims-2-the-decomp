/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

extern void *data_0213e434;
extern void *data_02139fa4;
extern u8 data_0211fb68;

s32 func_020d5368(s32);
void func_02046384(void *, s32, s32);

void func_02077678(u8 *arg0, s32 arg1, s8 arg2) {
    s32 m;
    u8 *q;
    u8 st;
    s32 e1;
    u8 n;
    s32 k;
    u8 *g;
    s32 ok;
    s32 off;
    u8 *t;
    s32 _crt;

    if (arg0[0] == 4) {
        return;
    }
    if ((*(u8 *) (arg0 + arg1 + 1) & 2) != 2) {
        arg0[0x24]             = arg0[0x24] + 1;
        *(s32 *) (arg0 + 0x28) = *(s32 *) ((u8 *) data_0213e434 + 0x480c);
    }
    q                                     = arg0 + 1;
    q[arg1]                               = q[arg1] | 2;
    *(s8 *) ((u8 *) data_02139fa4 + 0x18) = arg2;
    st                                    = arg0[0];
    if (st == 4) {
        ok = 1;
    } else {
        off = st * 0x114;
        ok  = 0;
        if ((s32) (&data_0211fb68)[off] > 0) {
            t   = (u8 *) ((u32) &data_0211fb68 + off);
            off = t[1];
            e1  = off;
            do {
                if ((*(u8 *) (arg0 + e1 + 1) & 1) != 1) {
                    ok = 0;
                    goto done;
                }
                if ((*(u8 *) (arg0 + (ok + off) + 1) & 2) != 2) {
                    ok = 0;
                    goto done;
                }
                ok++;
                e1++;
            } while (ok < t[0]);
        }
        ok = 1;
    }
done:
    if (ok != 0) {
        func_020d5368(0x18);
        g                    = data_02139fa4;
        *(s32 *) (g + 0xe38) = 0x992;
        *(s32 *) (g + 0xe3c) = -1;
        *(u8 *) (g + 0xe40)  = 0;
        n                    = arg0[0];
        if (n >= 5) {
            return;
        }
        m = n + 1;
        func_02046384(arg0 + 1, 0, 0x22);
        arg0[0x23] = 0;
        arg0[0x24] = 0;
        arg0[0]    = m;
    } else {
        func_020d5368(0x18);
        g                    = data_02139fa4;
        *(s32 *) (g + 0xe38) = 0x991;
        *(s32 *) (g + 0xe3c) = -1;
        *(u8 *) (g + 0xe40)  = 0;
    }
}
