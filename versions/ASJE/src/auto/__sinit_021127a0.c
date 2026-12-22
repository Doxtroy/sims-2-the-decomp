/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_021392f8[];
void func_02111f08(void *, s32, s32, void (*)(void), s32);
void func_0203d32c(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021127a0(void) {
    func_02111f08(data_021392f8, 2, 0x1D8, func_0203d32c, 0);
}
