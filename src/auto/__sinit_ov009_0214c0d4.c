/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_ov009_0214c220;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov009_0214c0d4(void) {
    data_ov009_0214c220 = 0x8000;
}
