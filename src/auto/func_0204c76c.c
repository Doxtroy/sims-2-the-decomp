/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_0213d798;
extern u32 *data_0213d79c;
extern u32 *data_0213d7a0;
extern u32 data_0213d7ac;

u32 func_0204c76c(void) {
    register u32 *p0 = data_0213d7a0, *p2 = data_0213d7a0 + 2, *pM = data_0213d7a0 + 397, s0, s1;
    register s32 j;

    if (data_0213d798 < -1) {
        register u32 x = (data_0213d7ac | 1U) & 0xFFFFFFFFU, *s = data_0213d7a0;
        register s32 i;

        for (data_0213d798 = 0, *s++ = x, i = 624; --i; *s++ = (x *= 69069U) & 0xFFFFFFFFU)
            ;
    }

    data_0213d798 = 624 - 1, data_0213d79c = data_0213d7a0 + 1;

    for (s0 = data_0213d7a0[0], s1 = data_0213d7a0[1], j = 624 - 397 + 1; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    }

    for (pM = data_0213d7a0, j = 397; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    }

    s1 = data_0213d7a0[0], *p0 = *pM ^ (((s0 & 0x80000000U) | (s1 & 0x7FFFFFFFU)) >> 1) ^ ((s1 & 1U) ? 0x9908B0DFU : 0U);
    s1 ^= (s1 >> 11);
    s1 ^= (s1 << 7) & 0x9D2C5680U;
    s1 ^= (s1 << 15) & 0xEFC60000U;
    return (s1 ^ (s1 >> 18));
}
