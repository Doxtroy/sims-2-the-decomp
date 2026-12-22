/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e5d0[];
void func_02111f08(void *, s32, s32, void (*)(void), s32);
void func_020b3cc8(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021172ac(void) {
    func_02111f08(data_0213e5d0, 6, 0x302, func_020b3cc8, 0);
}
