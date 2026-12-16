/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_0213f92c[5];
extern s32 data_0213f940[10];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02117424(void) {
    s32 *a    = data_0213f92c;
    s32 *b    = data_0213f940;
    s32 k800  = 0x800;
    s32 k1400 = 0x1400;
    s32 k1000 = 0x1000;
    a[0]      = k800;
    a[1]      = k1000;
    a[2]      = 0x2000;
    a[3]      = 0x4000;
    a[4]      = 0x8000;
    b[0]      = k800;
    b[1]      = 0xC00;
    b[2]      = k1000;
    b[3]      = k1400;
    b[4]      = k1400;
    b[5]      = k1400;
    b[6]      = k1400;
    b[7]      = k1400;
    b[8]      = k1400;
    b[9]      = k1400;
}
