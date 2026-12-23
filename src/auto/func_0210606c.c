/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0210606cObj {
    u8 unk_000[0x810];
    u16 unk_810;
} Func0210606cObj;

s32 func_021076ec(s32);                             /* extern */

s32 func_0210606c(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Func0210606cObj *obj = arg0;

    return (obj->unk_810 * func_021076ec(arg1 & ((1 << arg3) - 1))) + arg2;
}
