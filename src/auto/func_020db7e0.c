/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u8 unk_00[0x78];
    s32 unk_78;
    u8 unk_7c[0xc];
    s32 unk_88;
    s32 unk_8c;
    s32 unk_90;
} Snd;

void lbl_020fd410(u32, u32, u32, u32);

void func_020db7e0(Snd *s) {
    u32 mask = 1 << s->unk_88;

    if (s->unk_78 == 2) {
        mask |= 1 << s->unk_8c;
    }
    lbl_020fd410(mask, 0, 1 << s->unk_90, 0);
}
