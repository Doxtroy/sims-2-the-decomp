/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef union Func02100690Word {
    s32 value;
    u8 bytes[4];
} Func02100690Word;

typedef struct Func02100690Obj {
    u8 unk_00[8];
    u32 unk_08;
    u8 unk_0C[0x10];
    Func02100690Word unk_1C;
} Func02100690Obj;

u32 func_02100690(Func02100690Obj *arg0) {
    if (arg0->unk_1C.bytes[3] & 1) {
        return (u32) (arg0->unk_1C.value << 8) >> 8;
    }
    return arg0->unk_08;
}
