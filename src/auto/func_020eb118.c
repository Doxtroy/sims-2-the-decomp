/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    u32 buf;
    u32 *p;
    u32 bits;
} BitStream;

void func_020eb694(s8 *coef, BitStream *bs, s32 count);

/* residual block in the decoder's quadtree order */
typedef union {
    s64 words[8];
    s8 c[64];
} Coefs;

void func_020eb118(u8 *dst, s32 stride, BitStream *bs, s32 count, u8 *ref, s32 refStride) {
    Coefs coef = {0};
    u32 rs;

    func_020eb694(coef.c, bs, count);
    dst[0] = coef.c[0] + ref[0];
    dst[1] = coef.c[1] + ref[1];
    dst[2] = coef.c[4] + ref[2];
    dst[3] = coef.c[5] + ref[3];
    dst[4] = coef.c[8] + ref[4];
    dst[5] = coef.c[9] + ref[5];
    dst[6] = coef.c[12] + ref[6];
    dst[7] = coef.c[13] + ref[7];
    dst += stride;
    rs = refStride;
    ref += rs;
    dst[0] = coef.c[2] + ref[0];
    dst[1] = coef.c[3] + ref[1];
    dst[2] = coef.c[6] + ref[2];
    dst[3] = coef.c[7] + ref[3];
    dst[4] = coef.c[10] + ref[4];
    dst[5] = coef.c[11] + ref[5];
    dst[6] = coef.c[14] + ref[6];
    dst[7] = coef.c[15] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[24] + ref[0];
    dst[1] = coef.c[25] + ref[1];
    dst[2] = coef.c[44] + ref[2];
    dst[3] = coef.c[45] + ref[3];
    dst[4] = coef.c[16] + ref[4];
    dst[5] = coef.c[17] + ref[5];
    dst[6] = coef.c[20] + ref[6];
    dst[7] = coef.c[21] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[26] + ref[0];
    dst[1] = coef.c[27] + ref[1];
    dst[2] = coef.c[46] + ref[2];
    dst[3] = coef.c[47] + ref[3];
    dst[4] = coef.c[18] + ref[4];
    dst[5] = coef.c[19] + ref[5];
    dst[6] = coef.c[22] + ref[6];
    dst[7] = coef.c[23] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[28] + ref[0];
    dst[1] = coef.c[29] + ref[1];
    dst[2] = coef.c[32] + ref[2];
    dst[3] = coef.c[33] + ref[3];
    dst[4] = coef.c[48] + ref[4];
    dst[5] = coef.c[49] + ref[5];
    dst[6] = coef.c[52] + ref[6];
    dst[7] = coef.c[53] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[30] + ref[0];
    dst[1] = coef.c[31] + ref[1];
    dst[2] = coef.c[34] + ref[2];
    dst[3] = coef.c[35] + ref[3];
    dst[4] = coef.c[50] + ref[4];
    dst[5] = coef.c[51] + ref[5];
    dst[6] = coef.c[54] + ref[6];
    dst[7] = coef.c[55] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[36] + ref[0];
    dst[1] = coef.c[37] + ref[1];
    dst[2] = coef.c[40] + ref[2];
    dst[3] = coef.c[41] + ref[3];
    dst[4] = coef.c[56] + ref[4];
    dst[5] = coef.c[57] + ref[5];
    dst[6] = coef.c[60] + ref[6];
    dst[7] = coef.c[61] + ref[7];
    dst += stride;
    ref += rs;
    dst[0] = coef.c[38] + ref[0];
    dst[1] = coef.c[39] + ref[1];
    dst[2] = coef.c[42] + ref[2];
    dst[3] = coef.c[43] + ref[3];
    dst[4] = coef.c[58] + ref[4];
    dst[5] = coef.c[59] + ref[5];
    dst[6] = coef.c[62] + ref[6];
    dst[7] = coef.c[63] + ref[7];
}
