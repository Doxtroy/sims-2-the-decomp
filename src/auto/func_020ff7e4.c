/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

typedef struct Func020ff7e4Obj {
    u8 unk_00[0xC];
    // volatile: status word re-read back to back with no store between (ldr [r6, #12] twice), polled around a sleep
    volatile s32 unk_0C;
    u8 unk_10[0x4];
    s32 unk_14;
    u16 unk_18;
} Func020ff7e4Obj;

void func_020fa314(u16 *);
s32 func_020ff318(void *);

s32 func_020ff7e4(Func020ff7e4Obj *arg0) {
    s32 busy;
    s32 busy2;
    s32 owner;
    u32 intr;

    owner = 0;
    intr  = func_020fbea0();
    if (arg0->unk_0C & 1) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (busy != 0) {
        if (!(arg0->unk_0C & 0x44)) {
            owner = 1;
        } else {
            owner = 0;
        }
        if (owner != 0) {
            arg0->unk_0C |= 4;
            do {
                func_020fa314(&arg0->unk_18);
            } while (!(arg0->unk_0C & 0x40));
        } else {
            do {
                func_020fa314(&arg0->unk_18);
                if (arg0->unk_0C & 1) {
                    busy2 = 1;
                } else {
                    busy2 = 0;
                }
            } while (busy2 != 0);
        }
    }
    func_020fbeb4(intr);
    if (owner != 0) {
        return func_020ff318(arg0);
    }
    if (arg0->unk_14 == 0) {
        return 1;
    }
    return 0;
}
