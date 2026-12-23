/* compiler: 1.2/sp3 */
#include "m2c.h"

extern s32 data_02129e60[][64];

void func_020ea66c(u8 *out, s32 stride, s16 *in, s32 qi, u8 *pred, u32 pstride) {
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 c1, c2, c3, c4, c5, c6, c7;
    s32 *ws;
    u8 *p;
    s32 *q;
    s32 ctr;
    s32 step;
    s32 work[64];

    p  = pred;
    q  = data_02129e60[qi];
    ws = work;
    for (ctr = 8; ctr > 0; ctr--) {
        c2 = in[16];
        c1 = in[8];
        c3 = in[24];
        c4 = in[32];
        c5 = in[40];
        c6 = in[48];
        c7 = in[56];
        if ((c1 | c2 | c3 | c4 | c5 | c6 | c7) == 0) {
            s32 dc = (in[0] * q[0]) >> 11;
            ws[0]  = dc;
            ws[8]  = dc;
            ws[16] = dc;
            ws[24] = dc;
            ws[32] = dc;
            ws[40] = dc;
            ws[48] = dc;
            ws[56] = dc;
            in++;
            q++;
            ws++;
            continue;
        }

        tmp0 = (in[0] * q[0]) >> 11;
        tmp1 = (c2 * q[16]) >> 11;
        tmp2 = (c4 * q[32]) >> 11;
        tmp3 = (c6 * q[48]) >> 11;

        tmp10 = tmp0 + tmp2;
        tmp11 = tmp0 - tmp2;

        tmp13 = tmp1 + tmp3;
        tmp12 = (((tmp1 - tmp3) * 0xb50) >> 11) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        tmp4 = (c1 * q[8]) >> 11;
        tmp5 = (c3 * q[24]) >> 11;
        tmp6 = (c5 * q[40]) >> 11;
        tmp7 = (c7 * q[56]) >> 11;

        z13 = tmp6 + tmp5;
        z10 = tmp6 - tmp5;
        z11 = tmp4 + tmp7;
        z12 = tmp4 - tmp7;

        tmp7  = z11 + z13;
        tmp11 = ((z11 - z13) * 0xb50) >> 11;

        z5    = ((z10 + z12) * 0xec8) >> 11;
        tmp10 = ((z12 * 0x8a9) >> 11) - z5;
        tmp12 = ((z10 * -0x14e8) >> 11) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        ws[0]  = tmp0 + tmp7;
        ws[56] = tmp0 - tmp7;
        ws[8]  = tmp1 + tmp6;
        ws[48] = tmp1 - tmp6;
        ws[16] = tmp2 + tmp5;
        ws[40] = tmp2 - tmp5;
        ws[32] = tmp3 + tmp4;
        ws[24] = tmp3 - tmp4;

        in++;
        q++;
        ws++;
    }

    step = pstride;
    ws   = work;
    for (ctr = 0; ctr < 8; ctr++) {
        tmp10 = ws[0] + ws[4];
        tmp11 = ws[0] - ws[4];

        tmp13 = ws[2] + ws[6];
        tmp12 = (((ws[2] - ws[6]) * 0xb50) >> 11) - tmp13;

        tmp0 = tmp10 + tmp13;
        tmp3 = tmp10 - tmp13;
        tmp1 = tmp11 + tmp12;
        tmp2 = tmp11 - tmp12;

        z13 = ws[5] + ws[3];
        z10 = ws[5] - ws[3];
        z11 = ws[1] + ws[7];
        z12 = ws[1] - ws[7];

        tmp7  = z11 + z13;
        tmp11 = ((z11 - z13) * 0xb50) >> 11;

        z5    = ((z10 + z12) * 0xec8) >> 11;
        tmp10 = ((z12 * 0x8a9) >> 11) - z5;
        tmp12 = ((z10 * -0x14e8) >> 11) + z5;

        tmp6 = tmp12 - tmp7;
        tmp5 = tmp11 - tmp6;
        tmp4 = tmp10 + tmp5;

        out[0] = p[0] + ((tmp0 + tmp7 + 0x7f) >> 8);
        out[7] = p[7] + ((tmp0 - tmp7 + 0x7f) >> 8);
        out[1] = p[1] + ((tmp1 + tmp6 + 0x7f) >> 8);
        out[6] = p[6] + ((tmp1 - tmp6 + 0x7f) >> 8);
        out[2] = p[2] + ((tmp2 + tmp5 + 0x7f) >> 8);
        out[5] = p[5] + ((tmp2 - tmp5 + 0x7f) >> 8);
        out[3] = p[3] + ((tmp3 - tmp4 + 0x7f) >> 8);
        out[4] = p[4] + ((tmp3 + tmp4 + 0x7f) >> 8);

        ws += 8;
        p += step;
        out += stride;
    }
}
