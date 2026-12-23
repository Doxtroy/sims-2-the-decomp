/* compiler: 1.2/sp3 */
#include "m2c.h"

void func_020ea528(u8 *out, s32 stride, s16 *in, s32 *q) {
    s32 tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    s32 tmp10, tmp11, tmp12, tmp13;
    s32 z5, z10, z11, z12, z13;
    s32 c1, c2, c3, c4, c5, c6, c7;
    s32 *ws;
    u8 *out2;
    s32 ctr;
    s32 step;
    s32 x, y;
    u32 a, b, c, d;
    s32 work[64];

    out2 = out + stride;
    step = stride * 2;
    ws   = work;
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

    ws = work;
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

        x = tmp0 + tmp7;
        y = tmp0 - tmp7;
        a = (((x + 0x7f) >> 8) & 0xff);
        d = (((y + 0x7f) >> 8) & 0xff) << 16;
        x = tmp1 + tmp6;
        y = tmp1 - tmp6;
        a |= (((x + 0x7f) >> 8) & 0xff) << 16;
        d |= (((y + 0x7f) >> 8) & 0xff);
        x = tmp2 + tmp5;
        y = tmp2 - tmp5;
        b = (((x + 0x7f) >> 8) & 0xff);
        c = (((y + 0x7f) >> 8) & 0xff) << 16;
        x = tmp3 + tmp4;
        y = tmp3 - tmp4;
        c |= (((x + 0x7f) >> 8) & 0xff);
        b |= (((y + 0x7f) >> 8) & 0xff) << 16;
        a |= a << 8;
        d |= d << 8;
        c |= c << 8;
        b |= b << 8;
        ((u32 *) out)[0]  = a;
        ((u32 *) out)[1]  = b;
        ((u32 *) out)[2]  = c;
        ((u32 *) out)[3]  = d;
        ((u32 *) out2)[0] = a;
        ((u32 *) out2)[1] = b;
        ((u32 *) out2)[2] = c;
        ((u32 *) out2)[3] = d;

        ws += 8;
        out += step;
        out2 += step;
    }
}
