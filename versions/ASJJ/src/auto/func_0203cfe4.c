/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139534 {
    u8 unk0[0x2E];
    u16 unk2E;
    u8 unk30[0xA2 - 0x30];
    u16 unkA2;
    u8 unkA4[0x1D8 - 0xA4];
} Unk02139534;

extern Unk02139534 data_02139014[];
extern s32 data_027e0000;
void func_020f5fb8(s32, s32, s32);
void func_020f5f9c(s32);
void func_0203c574(void);

void func_0203cfe4(s32 arg) {
    if (data_027e0000 == 0) {
        func_020f5fb8(1, arg, 0);
    } else {
        func_020f5f9c(arg);
    }
    data_02139014[data_027e0000].unk2E = 0x100;
    data_02139014[data_027e0000].unkA2 = 0x100;
    func_0203c574();
}
