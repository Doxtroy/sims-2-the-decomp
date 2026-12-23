/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_0206adf0(s32 arg0, u32 *arg1) {
    u32 *lr = (u32 *) arg1[1];
    u32 *ip = (u32 *) arg1[2];
    s32 r4  = 1;
    u32 *r0v;

    for (;;) {
        if (lr == 0 && ip == 0) {
            return 0;
        }
        r0v = 0;
        if (lr != 0 && r4 != 0) {
            r0v = (u32 *) lr[0];
            lr  = (u32 *) lr[1];
        } else if (ip != 0 && r4 == 0) {
            r0v = (u32 *) ip[0];
            ip  = (u32 *) ip[2];
        }
        if (r0v != 0 && r0v[1] == 1) {
            return (s32) r0v;
        }
        r4 = (r4 == 0) ? 1 : 0;
    }
}
