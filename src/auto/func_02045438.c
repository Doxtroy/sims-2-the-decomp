/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02045438Node {
    s32 unk_00;
    struct Func02045438Node *unk_04;
    s32 unk_08;
} Func02045438Node;

typedef struct Func02045438Obj {
    u8 unk_00[0xC];
    Func02045438Node *unk_0C[5];
    Func02045438Node *unk_20;
    Func02045438Node *unk_24;
    u16 unk_28;
    u8 unk_2A[8];
    u8 unk_32;
} Func02045438Obj;

s32 func_02045438(void *arg0, s32 arg1) {
    Func02045438Obj *obj = arg0;
    Func02045438Node *prev;
    u16 r4;
    Func02045438Node *cur;
    cur         = obj->unk_0C[arg1];
    r4          = 1;
    obj->unk_20 = cur;
    if ((s32) obj->unk_32 > 1) {
        do {
            prev         = cur;
            cur          = obj->unk_0C[arg1] + r4;
            prev->unk_04 = cur;
            r4           = (u16) (r4 + 1);
        } while ((s32) r4 < (s32) obj->unk_32);
    }
    obj->unk_24 = cur;
    obj->unk_28 = (u16) (obj->unk_28 + obj->unk_32);
    return 1;
}
