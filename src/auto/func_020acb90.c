/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s8 data_02125a50[];
extern u16 data_02125ae8[];
void func_02046384(void *p, s32 v, s32 n);

void func_020acb90(s32 arg0, s32 *dst, s16 *src, s32 len) {
    s32 n;
    s32 pred;
    s32 idx;
    s32 step;
    s32 i;
    s32 j;
    s32 s;
    s32 diff;
    s32 code;
    u32 mask;
    s32 st;
    s32 delta;

    n    = (len + 7) & ~7;
    pred = 0;
    step = data_02125ae8[0];
    idx  = 0;
    func_02046384(dst, 0, n / 2);
    i      = 0;
    dst[0] = 0;
    for (; i < n; i++) {
        if (i >= len) {
            s = 0;
        } else {
            s = src[i];
        }
        diff = s - pred;
        if (diff >= 0) {
            code = 0;
        } else {
            diff = -diff;
            code = 8;
        }
        mask = 4;
        st   = step;
        for (j = 0; j < 3; j++) {
            if (diff >= st) {
                code |= mask;
                diff -= st;
            }
            st >>= 1;
            mask >>= 1;
        }
        dst[(i >> 3) + 1] |= code << ((i & 7) * 4);
        delta = step >> 3;
        if (code & 4) {
            delta += step;
        }
        if (code & 2) {
            delta += step >> 1;
        }
        if (code & 1) {
            delta += step >> 2;
        }
        if (code & 8) {
            delta = -delta;
        }
        pred += delta;
        if (pred > 0x7fff) {
            pred = 0x7fff;
        } else if (pred < -0x8000) {
            pred = -0x8000;
        }
        idx += data_02125a50[code];
        if (idx < 0) {
            idx = 0;
        } else if (idx > 88) {
            idx = 88;
        }
        step = data_02125ae8[idx];
    }
}
