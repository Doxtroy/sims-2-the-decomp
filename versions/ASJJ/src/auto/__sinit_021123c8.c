/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02138f18[];
void func_02111b30(void *, s32, s32, void (*)(void), s32);
void func_0203d3d8(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021123c8(void) {
    func_02111b30(data_02138f18, 2, 0x1D8, func_0203d3d8, 0);
}
