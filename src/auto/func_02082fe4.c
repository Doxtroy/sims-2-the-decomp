/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void *func_0204688c(s32, s32, s32);
void *func_0204a478(void *, s32 *, s16 *, s32);

void func_02082fe4(void **arg0, s32 *arg1) {
    s16 ids[2];
    volatile s32 a[3];
    volatile s32 b[3];
    s32 v[3];
    void *r;
    u8 *o;

    v[0]   = 0;
    v[1]   = 0;
    v[2]   = 0;
    ids[0] = 0xd26;
    ids[1] = 0xd25;
    r      = func_0204688c(0x1d4, 3, 4);
    if (r != NULL) {
        r = func_0204a478(r, v, ids, 2);
    }
    *arg0                = r;
    o                    = (u8 *) *arg0;
    *(s32 *) (o + 0x1c8) = 2;
    *(s32 *) (o + 0x1d0) = arg1[0];
    a[0]                 = 0x200;
    b[0]                 = 0x200;
    *(s32 *) (o + 0x2c)  = 0x200;
    a[1]                 = 0x400;
    b[1]                 = 0x400;
    *(s32 *) (o + 0x30)  = 0x400;
    a[2]                 = 0x19000;
    b[2]                 = 0x19000;
    *(s32 *) (o + 0x20)  = 0x19000;
    *(s32 *) (o + 0x44)  = arg1[1];
}
