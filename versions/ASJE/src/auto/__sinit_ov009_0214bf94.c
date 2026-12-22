/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_ov009_0214c0e0;

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov009_0214bf94(void) {
    data_ov009_0214c0e0 = 0x8000;
}
