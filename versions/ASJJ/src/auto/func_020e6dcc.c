/* compiler: 1.2/sp3 */
#include "m2c.h"

void func_020e65a0(s32 n, s32 *a, s32 *w);
void func_020e5d24(s32 n, s32 *a, s32 *w);
void func_020e5c84(s32 n, s32 *a, s32 nw, s32 *w);
void func_020e5be0(s32 n, s32 *a, s32 nw, s32 *w);

void func_020e6dcc(s32 n, s32 *a, s32 nw, s32 *w) {
    s32 j;
    s32 k;
    s32 l;

    l = n >> 2;
    while (l > 128) {
        for (k = l; k < n; k <<= 2) {
            for (j = k - l; j < n; j += 4 * k) {
                func_020e65a0(l, &a[j], &w[nw - (l >> 1)]);
                func_020e5d24(l, &a[k + j], &w[nw - l]);
                func_020e65a0(l, &a[2 * k + j], &w[nw - (l >> 1)]);
            }
        }
        func_020e65a0(l, &a[n - l], &w[nw - (l >> 1)]);
        l >>= 2;
    }
    for (k = l; k < n; k <<= 2) {
        for (j = k - l; j < n; j += 4 * k) {
            func_020e65a0(l, &a[j], &w[nw - (l >> 1)]);
            func_020e5c84(l, &a[j], nw, w);
            func_020e5d24(l, &a[k + j], &w[nw - l]);
            func_020e5be0(l, &a[k + j], nw, w);
            func_020e65a0(l, &a[2 * k + j], &w[nw - (l >> 1)]);
            func_020e5c84(l, &a[2 * k + j], nw, w);
        }
    }
    func_020e65a0(l, &a[n - l], &w[nw - (l >> 1)]);
    func_020e5c84(l, &a[n - l], nw, w);
}
