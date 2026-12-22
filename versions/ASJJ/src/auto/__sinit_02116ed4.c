/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e238[];
void func_02111b30(void *, s32, s32, void (*)(void), s32);
void func_020b3bd8(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116ed4(void) {
    func_02111b30(data_0213e238, 6, 0x302, func_020b3bd8, 0);
}
