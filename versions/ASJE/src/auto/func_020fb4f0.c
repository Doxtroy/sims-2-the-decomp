/* compiler: 1.2/sp2p3 */
#include "m2c.h"

// ASM: CP15 read: mrc p15, 0, r0, c6, c2, 0
// clang-format off
asm void func_020fb4f0(void) {
    mrc p15, 0, r0, c6, c2, 0
    bx lr
}
// clang-format on
