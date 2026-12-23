/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 unk_000[0xe34];
    s32 unk_e34;
} Obj;

extern s32 data_0211e138[];
extern s32 data_027e0004;
extern u32 data_021392cc;
void func_020ffad4(s32);
void func_020ffb28(s32);
void func_020fcae8(void);
u32 func_02103c48(void);
void func_020fcad0(void);
void func_0203e3d4(void);

/* Changes the requested state; when the card id no longer matches the one saved at boot (card pulled out) it stops. */
void func_02046b80(Obj *obj, s32 idx) {
    s32 state = data_0211e138[idx];
    u32 id;

    if (obj->unk_e34 != state && obj->unk_e34 != -1) {
        func_020ffad4(0);
    }
    obj->unk_e34 = state;
    if (obj->unk_e34 == -1) {
        return;
    }
    func_020ffb28(0);
    if (!(data_027e0004 & 0x40000000)) {
        return;
    }
    func_020fcae8();
    id = func_02103c48();
    func_020fcad0();
    if (id == data_021392cc) {
        return;
    }
    func_0203e3d4();
    while (1) {
    }
}
