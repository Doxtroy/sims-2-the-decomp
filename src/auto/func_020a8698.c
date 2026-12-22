/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Hardware divider and square root registers, saved around the update (func_02100f00 / func_02100e94). */
struct Func020a8698MathState {
    u32 div[4];
    u32 sqrt[2];
    u16 divMode;
    u16 sqrtMode;
};

struct Func020a8698Flags {
    u8 unk_00[0xb];
    // volatile: func_020d5fbc sets bit 0x40 here while func_020d4edc holds bit 0x80
    volatile u8 unk_0B;
};

struct Func020a8698Config {
    u8 unk_00[0xc];
    u32 unk_0C;
};

struct Func020a8698Obj {
    u8 unk_00[0x8bc];
    s32 unk_8BC;
    u8 unk_8C0[0xa52 - 0x8c0];
    u8 unk_A52;
    u8 unk_A53[0xa6c - 0xa53];
    u8 unk_A6C;
    u8 unk_A6D;
};

extern struct Func020a8698Flags data_021424f8;
extern struct Func020a8698Config data_02142848;

void func_02100f00(struct Func020a8698MathState *);
void func_020d8a70(void);
void func_02100e94(struct Func020a8698MathState *);
void func_020fa034(s32);

/* Thread entry: runs the update until unk_A6D becomes 1, then acknowledges with 2. */
void func_020a8698(struct Func020a8698Obj *obj) {
    struct Func020a8698MathState math;

    do {
        if ((obj->unk_A52 & 1) == 0 && (data_02142848.unk_0C & 4) == 0) {
            data_021424f8.unk_0B;
            func_02100f00(&math);
            obj->unk_A52 &= ~8;
            obj->unk_A52 |= 0x20;
            while ((obj->unk_A52 & 8) == 0) {
                func_020d8a70();
            }
            obj->unk_A52 &= ~0x20;
            func_02100e94(&math);
        } else {
            obj->unk_A6C |= 1;
        }
        func_020fa034(obj->unk_8BC);
    } while (obj->unk_A6D != 1);
    obj->unk_A6D = 2;
}
