/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_020f7dc4(s32 *);                           /* extern */
s32 func_020f7d98(s32 *);                           /* extern */

void func_020f8094(void) {
    s32 sp4;
    s32 sp0;

    *(s32 *) 0x04000600 |= 0x8000;
    do {

    } while (func_020f7dc4(&sp4) != 0);
    do {

    } while (func_020f7d98(&sp0) != 0);
    *(s32 *) 0x04000440 = 3;
    *(s32 *) 0x04000454 = 0;
    *(s32 *) 0x04000440 = 0;
    if (sp0 != 0) {
        *(s32 *) 0x04000448 = sp0;
    }
    *(s32 *) 0x04000454 = 0;
    *(s32 *) 0x04000440 = 2;
    *(s32 *) 0x04000448 = sp4;
    *(s32 *) 0x04000454 = 0;
}
