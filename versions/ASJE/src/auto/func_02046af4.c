/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 unk_000[0xe34];
    s32 unk_e34;
} Obj;

extern s32 data_0211e510[];
extern s32 data_027e0004;
extern u32 data_021396ac;
void func_020ffeac(s32);
void func_020fff00(s32);
void func_020fcec0(void);
u32 func_02104020(void);
void func_020fcea8(void);
void func_0203e328(void);

/* Changes the requested state; when the card id no longer matches the one saved at boot (card pulled out) it stops. */
void func_02046af4(Obj *obj, s32 idx) {
    s32 state = data_0211e510[idx];
    u32 id;

    if (obj->unk_e34 != state && obj->unk_e34 != -1) {
        func_020ffeac(0);
    }
    obj->unk_e34 = state;
    if (obj->unk_e34 == -1) {
        return;
    }
    func_020fff00(0);
    if (!(data_027e0004 & 0x40000000)) {
        return;
    }
    func_020fcec0();
    id = func_02104020();
    func_020fcea8();
    if (id == data_021396ac) {
        return;
    }
    func_0203e328();
    while (1) {
    }
}
