/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct EndCatchInfo {
    s32 unk_00;
    u8 unk_04[4];
    M2C_UNK (*unk_08)(s32, M2C_UNK);
} EndCatchInfo;

void __end__catch(void *arg0) {
    EndCatchInfo *info = arg0;
    M2C_UNK (*dtor)(s32, M2C_UNK);
    s32 object;

    object = info->unk_00;
    if (object == 0) {
        return;
    }
    dtor = info->unk_08;
    if (dtor == NULL) {
        return;
    }
    dtor(object, -1);
}
