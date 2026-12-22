/* compiler: 1.2/sp3 */
#include "m2c.h"
void func_020e6978(s32 n, s32 *a, s32 *w);
void func_020e60fc(s32 n, s32 *a, s32 *w);
void func_020e605c(s32 n, s32 *a, s32 nw, s32 *w);
void func_020e5fb8(s32 n, s32 *a, s32 nw, s32 *w);

void func_020e6f20(s32 n, s32 *a, s32 nw, s32 *w) {
    s32 j, k, l, m;

    m = n >> 1;
    l = n >> 2;
    while (l > 128) {
        for (k = l; k < m; k <<= 2) {
            for (j = k - l; j < m; j += 2 * k) {
                func_020e6978(l, &a[j], &w[nw - (l >> 1)]);
                func_020e6978(l, &a[m + j], &w[nw - (l >> 1)]);
            }
            for (j = 2 * k - l; j < m; j += 4 * k) {
                func_020e60fc(l, &a[j], &w[nw - l]);
                func_020e60fc(l, &a[m + j], &w[nw - l]);
            }
        }
        l >>= 2;
    }
    for (k = l; k < m; k <<= 2) {
        for (j = k - l; j < m; j += 2 * k) {
            func_020e6978(l, &a[j], &w[nw - (l >> 1)]);
            func_020e605c(l, &a[j], nw, w);
            func_020e6978(l, &a[m + j], &w[nw - (l >> 1)]);
            func_020e605c(l, &a[m + j], nw, w);
        }
        for (j = 2 * k - l; j < m; j += 4 * k) {
            func_020e60fc(l, &a[j], &w[nw - l]);
            func_020e5fb8(l, &a[j], nw, w);
            func_020e60fc(l, &a[m + j], &w[nw - l]);
            func_020e5fb8(l, &a[m + j], nw, w);
        }
    }
}
