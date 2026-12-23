/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 unk_000[0xe34];
    s32 unk_e34;
} Obj;

extern s32 data_0211e64c[];
extern s32 data_027e0004;
extern u32 data_021397ec;
void func_020fffe8(s32);
void func_0210003c(s32);
void func_020fcffc(void);
u32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);

/* Changes the requested state; when the card id no longer matches the one saved at boot (card pulled out) it stops. */
void func_02046b6c(Obj *obj, s32 idx) {
    s32 state = data_0211e64c[idx];
    u32 id;

    if (obj->unk_e34 != state && obj->unk_e34 != -1) {
        func_020fffe8(0);
    }
    obj->unk_e34 = state;
    if (obj->unk_e34 == -1) {
        return;
    }
    func_0210003c(0);
    if (!(data_027e0004 & 0x40000000)) {
        return;
    }
    func_020fcffc();
    id = func_0210415c();
    func_020fcfe4();
    if (id == data_021397ec) {
        return;
    }
    func_0203e3a0();
    while (1) {
    }
}
