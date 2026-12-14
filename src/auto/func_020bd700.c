/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020bd700Hdr {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func020bd700Hdr;

typedef struct Func020bd700Sub {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func020bd700Sub;

typedef struct Func020bd700Obj {
    s8 unk_00;
    u8 unk_01[3];
    u8 unk_04[0x54];
    u8 unk_58[4];
    Func020bd700Hdr *unk_5C;
} Func020bd700Obj;

M2C_UNK func_020bc1a8();                         /* extern */
M2C_UNK func_020ee810();              /* extern */

void func_020bd700(Func020bd700Obj *arg0) {
    Func020bd700Hdr *hdr;

    func_020bc1a8(arg0->unk_58);
    hdr = arg0->unk_5C;
    func_020ee810(arg0->unk_04, (u8 *) hdr + ((Func020bd700Sub *) ((u8 *) hdr + hdr->unk_0E))->unk_0C);
    arg0->unk_00 = 1;
}
