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

void func_020c8c24();
u16 func_021051ec(void);
s32 func_0210a638(u8 *);
void *func_02046808(s32, s32, s32);
void func_0204630c(void *, s32, u32);
s32 func_02105958(void (*)(void *), ParentParam *);
void func_020c6464(void *);

extern SaveState data_0213d670;
extern ParentParam data_021400c0;
extern u8 data_02135104;
extern u8 data_021356a8;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern u8 data_02135b2c;
extern u8 data_02135b34;
extern u8 data_02135b38;
extern u8 data_02135f74;
extern u8 data_02135f88;
extern u8 data_02140020;
extern s32 data_02140050;
extern s32 data_0214005c;
extern s32 data_02140068;
extern s32 data_0214006c;

s32 func_020c61a0(s32 mode, u16 arg1, u16 arg2, u16 arg3, u8 arg4) {
    u32 i;
    s32 r;
    s32 v2;
    enum {
        THREE = 3
    } three;
    enum {
        NINE = 9
    } nine;

    data_02140068 = mode;
    data_02140020 = arg4;
    func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
    three         = THREE;
    data_0214005c = three;
    func_020c8c24(&data_02135b34, data_02135a44[three]);
    data_021400c0.unkC  = arg1;
    data_021400c0.unk32 = arg2;
    data_021400c0.unk18 = func_021051ec();
    data_021400c0.unk34 = 0x200;
    data_021400c0.unk36 = 0x7C;
    data_021400c0.unk16 = 0;
    data_021400c0.unk12 = 0;
    data_021400c0.unkE  = 1;
    data_021400c0.unk10 = arg3;
    data_021400c0.unk14 = mode == 2 ? 1 : 0;
    data_021400c0.gameInfo =
        func_02046808((func_0210a638(data_0213d670.profiles[data_0213d670.current].name) + 1) * 2, 3, 0x20);
    data_021400c0.gameInfoLen = (func_0210a638(data_0213d670.profiles[data_0213d670.current].name) + 1) * 2;
    func_0204630c(data_021400c0.gameInfo, 0, data_021400c0.gameInfoLen);
    for (i = 0; i < data_021400c0.gameInfoLen / sizeof(u16); i++) {
        data_021400c0.gameInfo[i] = data_0213d670.profiles[data_0213d670.current].name[i];
    }
    switch (mode) {
        case 0:
        case 2:
        case 4:
            func_020c8c24(&data_02135f88, &data_021356a8, data_0214005c);
            data_02140050 = 0x20;
            func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
            three         = THREE;
            data_0214005c = three;
            func_020c8c24(&data_02135b34, data_02135a44[three]);
            r = func_02105958(func_020c6464, &data_021400c0);
            if (r != 2) {
                if (r >= 0 && (u32) r < 0x17) {
                    v2 = data_02135a6c[r];
                } else {
                    v2 = (s32) &data_02135104;
                }
                func_020c8c24(&data_02135f74, &data_021356a8, v2);
                if (data_0214005c != 9) {
                    data_0214006c = r;
                }
                func_020c8c24(&data_02135b2c, data_02135a44[data_0214005c]);
                nine          = NINE;
                data_0214005c = nine;
                func_020c8c24(&data_02135b34, data_02135a44[nine]);
                return 0;
            }
            return 1;
        default:
            func_020c8c24(&data_02135b38, mode);
            return 0;
    }
}
