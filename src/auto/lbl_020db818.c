/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u8 pad00[0x78];
    s32 unk78;
    u8 pad7C[0xC];
    s32 unk88;
    s32 unk8C;
    s32 unk90;
} Obj;

void func_020fd2b8(s32, s32);
extern s32 data_02142ec8;
extern s32 data_02142ecc;

// Declared as returning a value but never returns one: the target keeps r0 reserved.
s32 lbl_020db818(Obj *o) {
    s32 a = o->unk90;
    s32 b;
    s32 c;

    if (a >= 0 && a <= 7) {
        data_02142ecc |= 1 << a;
    }
    b = o->unk88;
    if (b >= 0 && b <= 15) {
        func_020fd2b8(1 << b, 0);
        data_02142ec8 |= 1 << b;
    }
    if (o->unk78 == 2) {
        c = o->unk8C;
        if (c >= 0 && c <= 15) {
            func_020fd2b8(1 << c, 0);
            data_02142ec8 |= 1 << c;
        }
    }
}
