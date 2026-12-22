/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Profile {
    u8 pad0[0x1C];
    u8 name[0x14];
} Profile; /* 0x30 */

typedef struct SaveState {
    u8 pad0[8];
    Profile profiles[3];
    u8 pad98[0xC];
    s32 current;
} SaveState;

typedef struct ParentParam {
    u16 *gameInfo;
    u16 gameInfoLen;
    u16 pad6;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 pad1A[12];
    u16 unk32;
    u16 unk34;
    u16 unk36;
} ParentParam;

void func_020c87d4();
u16 func_02104e14(void);
s32 func_0210a260(u8 *);
void *func_02046894(s32, s32, s32);
void func_02046398(void *, s32, u32);
s32 func_02105580(void (*)(void *), ParentParam *);
void func_020c6014(void *);

extern SaveState data_0213d290;
extern ParentParam data_0213fd20;
extern u8 data_02134d30;
extern u8 data_021352d4;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern u8 data_02135758;
extern u8 data_02135760;
extern u8 data_02135764;
extern u8 data_02135ba0;
extern u8 data_02135bb4;
extern u8 data_0213fc88;
extern s32 data_0213fcb8;
extern s32 data_0213fcc4;
extern s32 data_0213fcd0;
extern s32 data_0213fcd4;

s32 func_020c5d50(s32 mode, u16 arg1, u16 arg2, u16 arg3, u8 arg4) {
    u32 i;
    s32 r;
    s32 v2;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_0213fcd0 = mode;
    data_0213fc88 = arg4;
    func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
    three         = THREE;
    data_0213fcc4 = three;
    func_020c87d4(&data_02135760, data_02135670[three]);
    data_0213fd20.unkC  = arg1;
    data_0213fd20.unk32 = arg2;
    data_0213fd20.unk18 = func_02104e14();
    data_0213fd20.unk34 = 0x200;
    data_0213fd20.unk36 = 0x7C;
    data_0213fd20.unk16 = 0;
    data_0213fd20.unk12 = 0;
    data_0213fd20.unkE  = 1;
    data_0213fd20.unk10 = arg3;
    data_0213fd20.unk14 = mode == 2 ? 1 : 0;
    data_0213fd20.gameInfo =
        func_02046894((func_0210a260(data_0213d290.profiles[data_0213d290.current].name) + 1) * 2, 3, 0x20);
    data_0213fd20.gameInfoLen = (func_0210a260(data_0213d290.profiles[data_0213d290.current].name) + 1) * 2;
    func_02046398(data_0213fd20.gameInfo, 0, data_0213fd20.gameInfoLen);
    for (i = 0; i < data_0213fd20.gameInfoLen / sizeof(u16); i++) {
        data_0213fd20.gameInfo[i] = data_0213d290.profiles[data_0213d290.current].name[i];
    }
    switch (mode) {
        case 0:
        case 2:
        case 4:
            func_020c87d4(&data_02135bb4, &data_021352d4, data_0213fcc4);
            data_0213fcb8 = 0x20;
            func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
            three         = THREE;
            data_0213fcc4 = three;
            func_020c87d4(&data_02135760, data_02135670[three]);
            r = func_02105580(func_020c6014, &data_0213fd20);
            if (r != 2) {
                if (r >= 0 && (u32) r < 0x17) {
                    v2 = data_02135698[r];
                } else {
                    v2 = (s32) &data_02134d30;
                }
                func_020c87d4(&data_02135ba0, &data_021352d4, v2);
                if (data_0213fcc4 != 9) {
                    data_0213fcd4 = r;
                }
                func_020c87d4(&data_02135758, data_02135670[data_0213fcc4]);
                nine          = NINE;
                data_0213fcc4 = nine;
                func_020c87d4(&data_02135760, data_02135670[nine]);
                return 0;
            }
            return 1;
        default:
            func_020c87d4(&data_02135764, mode);
            return 0;
    }
}
