/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 func_0207794c(void *);
extern u8 *volatile data_0213df5c;
extern void *data_0213e0a8;
s32 func_020735bc(void) {
    u8 t;
    u8 *b;
    u8 *a;
    if (M2C_FIELD(data_0213e0a8, s32 *, 0xF4) != 0x14) {
        return 0;
    }
    b = data_0213df5c;
    a = b + 0x2f80;
    t = b[0x2f80];
    if (t == 0) {
        return 0;
    }
    if ((t == 3) && (func_0207794c(a) != 0)) {
        return 0;
    }
    if (data_0213df5c[0x2f80] == 4) {
        return 0;
    }
    return 1;
}
