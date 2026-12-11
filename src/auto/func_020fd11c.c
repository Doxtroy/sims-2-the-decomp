/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fd11cMsg {
    u8 unk_00[4];
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
} Func020fd11cMsg;

Func020fd11cMsg *func_020fda5c(s32);
void func_020fda14();

void func_020fd11c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Func020fd11cMsg *msg;

    msg = func_020fda5c(1);
    if (msg == NULL) {
        return;
    }
    msg->unk_04 = arg0;
    msg->unk_08 = arg1;
    msg->unk_0C = arg2;
    msg->unk_10 = arg3;
    msg->unk_14 = arg4;
    func_020fda14();
}
