/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK func_020fa314(M2C_UNK);                     /* extern */
M2C_UNK func_020fae94(s32 *, M2C_UNK);              /* extern */
M2C_UNK func_020faeb8();                            /* extern */
s32 func_020fbea0();                                /* extern */
M2C_UNK func_020fbeb4(s32);                         /* extern */
M2C_UNK func_020fbf10(M2C_UNK);                     /* extern */
s32 func_020fe03c(M2C_UNK, s32 *, M2C_UNK);         /* extern */
s32 func_020fe0f0(M2C_UNK, M2C_UNK);                /* extern */

typedef struct Func02104708Obj {
    s32 *unk_00;
    s32 *unk_04;
    u8 unk_08[0x2C];
    /* The ROM rereads +0x34 right after testing it with no store between, and the wait loop polls
     * bit 0x20 until another context (the request-done callback) clears it. */
    // volatile: flag word shared with the completion callback (see above)
    volatile s32 unk_34;
} Func02104708Obj;

s32 func_02104708(Func02104708Obj *obj, s32 *buf, s32 tries) {
    s32 *first;
    s32 result;
    s32 state;
    s32 n;

    n = tries;
    if (!(obj->unk_34 & 2)) {
        obj->unk_34 = obj->unk_34 | 2;
        if (func_020fe0f0(0xB, 1) == 0) {
            do {
                func_020fbf10(0x64);
            } while (func_020fe0f0(0xB, 1) == 0);
        }
        func_02104708(obj, NULL, 1);
    }
    func_020fae94(obj->unk_00, 0x40);
    func_020faeb8();
retry:
    obj->unk_04 = buf;
    obj->unk_34 = obj->unk_34 | 0x20;
    while (func_020fe03c(0xB, buf, 1) < 0) {
    }
    if (buf == NULL) {
        first = obj->unk_00;
        while (func_020fe03c(0xB, first, 1) < 0) {
        }
    }
    state = func_020fbea0();
    if (obj->unk_34 & 0x20) {
        do {
            func_020fa314(0);
        } while (obj->unk_34 & 0x20);
    }
    func_020fbeb4(state);
    result = *obj->unk_00;
    if (result == 4) {
        n -= 1;
        if (n > 0) {
            goto retry;
        }
    }
    if (result == 0) {
        return 1;
    }
    return 0;
}
