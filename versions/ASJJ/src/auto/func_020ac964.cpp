/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" void func_020ac964(void);
extern "C" void func_0204e378(s32, s32, s32, s32, s32, s32);
extern "C" void func_0205890c(void);
extern u8 data_02139a84;
extern u8 data_0213d348;
extern u8 data_0213d290;
extern "C" void func_020ac964(void) {
    u8 *o;
    s32 s;
    o = *(u8 **) (*(u8 **) &data_02139a84 + 0xdac);
    s = *(u8 *) (o + 0x28);
    if (s != 0xff) {
        *(u8 *) (o + 0x28) = 0xff;
        func_0204e378(*(s32 *) &data_0213d348, 3, *(s32 *) (&data_0213d290 + 0xa4), s, *(s32 *) (o + 0x148),
                      (s32) func_020ac964);
    } else {
        func_0205890c();
    }
}
