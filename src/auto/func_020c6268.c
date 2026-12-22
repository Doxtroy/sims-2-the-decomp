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

void func_020c8cec();
u16 func_02105328(void);
s32 func_0210a774(u8 *);
void *func_02046880(s32, s32, s32);
void func_02046384(void *, s32, u32);
s32 func_02105a94(void (*)(void *), ParentParam *);
void func_020c652c(void *);

extern SaveState data_0213d7b0;
extern ParentParam data_02140200;
extern u8 data_02135244;
extern u8 data_021357e8;
extern s32 data_02135b84[];
extern s32 data_02135bac[];
extern u8 data_02135c6c;
extern u8 data_02135c74;
extern u8 data_02135c78;
extern u8 data_021360b4;
extern u8 data_021360c8;
extern u8 data_02140160;
extern s32 data_02140190;
extern s32 data_0214019c;
extern s32 data_021401a8;
extern s32 data_021401ac;

s32 func_020c6268(s32 mode, u16 arg1, u16 arg2, u16 arg3, u8 arg4) {
    u32 i;
    s32 r;
    s32 v2;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_021401a8 = mode;
    data_02140160 = arg4;
    func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
    three         = THREE;
    data_0214019c = three;
    func_020c8cec(&data_02135c74, data_02135b84[three]);
    data_02140200.unkC  = arg1;
    data_02140200.unk32 = arg2;
    data_02140200.unk18 = func_02105328();
    data_02140200.unk34 = 0x200;
    data_02140200.unk36 = 0x7C;
    data_02140200.unk16 = 0;
    data_02140200.unk12 = 0;
    data_02140200.unkE  = 1;
    data_02140200.unk10 = arg3;
    data_02140200.unk14 = mode == 2 ? 1 : 0;
    data_02140200.gameInfo =
        func_02046880((func_0210a774(data_0213d7b0.profiles[data_0213d7b0.current].name) + 1) * 2, 3, 0x20);
    data_02140200.gameInfoLen = (func_0210a774(data_0213d7b0.profiles[data_0213d7b0.current].name) + 1) * 2;
    func_02046384(data_02140200.gameInfo, 0, data_02140200.gameInfoLen);
    for (i = 0; i < data_02140200.gameInfoLen / sizeof(u16); i++) {
        data_02140200.gameInfo[i] = data_0213d7b0.profiles[data_0213d7b0.current].name[i];
    }
    switch (mode) {
        case 0:
        case 2:
        case 4:
            func_020c8cec(&data_021360c8, &data_021357e8, data_0214019c);
            data_02140190 = 0x20;
            func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
            three         = THREE;
            data_0214019c = three;
            func_020c8cec(&data_02135c74, data_02135b84[three]);
            r = func_02105a94(func_020c652c, &data_02140200);
            if (r != 2) {
                if (r >= 0 && (u32) r < 0x17) {
                    v2 = data_02135bac[r];
                } else {
                    v2 = (s32) &data_02135244;
                }
                func_020c8cec(&data_021360b4, &data_021357e8, v2);
                if (data_0214019c != 9) {
                    data_021401ac = r;
                }
                func_020c8cec(&data_02135c6c, data_02135b84[data_0214019c]);
                nine          = NINE;
                data_0214019c = nine;
                func_020c8cec(&data_02135c74, data_02135b84[nine]);
                return 0;
            }
            return 1;
        default:
            func_020c8cec(&data_02135c78, mode);
            return 0;
    }
}
