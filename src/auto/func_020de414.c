#include "m2c.h"

s32 func_020daea8();                                /* extern */

typedef struct Func020de414Obj {
    u8 unk_000[0x258];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    u8 unk_270[0xC0];
    s32 unk_330;
} Func020de414Obj;

void func_020de414(void *arg0) {
    Func020de414Obj *obj = (Func020de414Obj *) arg0;

    if (obj->unk_268 != 0) {
        return;
    }
    obj->unk_268 = func_020daea8();
    obj->unk_26C = obj->unk_258 - 1;
    obj->unk_330 = 0;
}
