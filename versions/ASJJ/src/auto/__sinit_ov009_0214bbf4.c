/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_ov009_0214bd40;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov009_0214bbf4(void) {
    data_ov009_0214bd40 = 0x8000;
}
