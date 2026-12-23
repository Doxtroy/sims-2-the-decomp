/* compiler: 1.2/sp3 */
#include "m2c.h"

void func_020e906c(s32 n, s32 *ip, s32 *a) {
    s32 i, j, j1, k, k1, l, m, m2;
    s32 xr, xi, yr, yi;

    ip[0] = 0;
    l     = n;
    m     = 1;
    while ((m << 3) < l) {
        l >>= 1;
        for (i = 0; i < m; i++) {
            ip[(u32) (m + i)] = ip[i] + l;
        }
        m <<= 1;
    }
    m2 = 2 * m;
    if ((m << 3) == l) {
        for (k = 0; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1                = 2 * j + ip[k];
                k1                = 2 * k + ip[j];
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 -= m2;
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += 2 * m2;
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
            }
            k1                = 2 * k + ip[k];
            a[(u32) (k1 + 1)] = -a[(u32) (k1 + 1)];
            j1                = k1 + m2;
            k1                = j1 + m2;
            xr                = a[j1];
            xi                = -a[(u32) (j1 + 1)];
            yr                = a[k1];
            yi                = -a[(u32) (k1 + 1)];
            a[j1]             = yr;
            a[(u32) (j1 + 1)] = yi;
            a[k1]             = xr;
            a[(u32) (k1 + 1)] = xi;
            k1 += m2;
            a[(u32) (k1 + 1)] = -a[(u32) (k1 + 1)];
        }
    } else {
        a[1]              = -a[1];
        a[(u32) (m2 + 1)] = -a[(u32) (m2 + 1)];
        for (k = 1; k < m; k++) {
            for (j = 0; j < k; j++) {
                j1                = 2 * j + ip[k];
                k1                = 2 * k + ip[j];
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
                j1 += m2;
                k1 += m2;
                xr                = a[j1];
                xi                = -a[(u32) (j1 + 1)];
                yr                = a[k1];
                yi                = -a[(u32) (k1 + 1)];
                a[j1]             = yr;
                a[(u32) (j1 + 1)] = yi;
                a[k1]             = xr;
                a[(u32) (k1 + 1)] = xi;
            }
            k1                     = 2 * k + ip[k];
            a[(u32) (k1 + 1)]      = -a[(u32) (k1 + 1)];
            a[(u32) (k1 + m2 + 1)] = -a[(u32) (k1 + m2 + 1)];
        }
    }
}
