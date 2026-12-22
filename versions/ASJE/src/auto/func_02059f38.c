/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213e2f4[];
extern u8 data_0213e2e0;
extern u8 data_02131ddc;

void func_020519d8(s32 a, s32 b, s32 c);
u8 *func_020521e0(s32 a);
void func_0210a560(u8 *a, u8 *b);
s32 func_020512c0(s32 a, s32 b, s32 c, u8 *d, s32 e);
u8 *func_020516f8(u8 *a, s32 b);
void func_02050970(s32 a, s32 b);
void func_02050a78(u8 *a, s32 b);
s32 func_020d4ea0(s32 a);
s32 func_020d5880(s32 a);
void func_02108100(u8 *a, u8 *b, u8 *c);
s32 func_020513ac(s32 a, s32 b, s32 c, s32 d, u8 **e, s32 f, s32 *g);

void func_02059f38(u8 *arg0, s32 *arg1, u8 *arg2) {
    u8 *r;
    u8 *q;
    s32 lim;
    u8 *qq;
    u8 n;
    u8 i;
    s32 top;

    if (arg0[0x861] != 0) {
        top = (s8) arg0[0x8a];
        if (top <= 0 && top < 4) {
            if ((s8) arg0[0x89] == 0) {
                func_020519d8(6, 0, -1);
            } else {
                func_020519d8(5, 0, -1);
            }
            r = func_020521e0(*(u16 *) (arg0 + 0x44) + 0x143);
            func_0210a560(arg2, r);
            *arg1 = func_020512c0(*arg1, 0x80, -(s32) (s8) arg0[0x8a] * 0x14 + 0x2e, arg2, 1);
        }
        lim = 0x7fffffff;
        r   = func_020521e0(*(s32 *) (arg0 + 0x40));
        i   = 1;
        while (r != 0 && *r != 0) {
            r = func_020516f8(r, 0xaa);
            i = (i + 1) & 0xff;
        }
        i = 0;
        do {
            if (i == 0 && *(s32 *) (arg0 + i * 4 + 0x2c) == 0) {
                func_02050a78((u8 *) (*(s32 *) data_0213e2f4 + 0x53), 0);
            } else if ((arg0 + i)[0x3c] != 0 || *(s32 *) (arg0 + i * 4 + 0x2c) == 0) {
                func_02050970(*(s32 *) (arg0 + i * 4 + 0x2c), i);
            } else {
                func_02050a78(func_020521e0(*(s32 *) (arg0 + i * 4 + 0x2c)), i);
            }
            i = i + 1;
        } while (i < 4);
        r = func_020521e0(*(s32 *) (arg0 + 0x40));
        func_0210a560(arg2, r);
        q = arg2;
        n = 1;
        if (*q != 0) {
            do {
                top = (s8) arg0[0x8a];
                if (top - n <= 0 && n - top < 4) {
                    if ((s8) arg0[0x89] == n) {
                        func_020519d8(6, 0, -1);
                    } else {
                        func_020519d8(5, 0, -1);
                    }
                    qq    = q;
                    *arg1 = func_020513ac(*arg1, 0x80, (n - (s8) arg0[0x8a]) * 0x14 + 0x2e, 0xaa, &qq, 1, &lim);
                    q     = qq;
                } else {
                    q = func_020516f8(q, 0xaa);
                }
                n = n + 1;
            } while (*q != 0);
        }
        data_0213e2e0 = n;
        if (arg0[0x25] != 0) {
            if (func_020d4ea0(*(s32 *) (arg0 + 0x4c)) == 0) {
                *(s32 *) (arg0 + 0x4c) = func_020d5880(*(s32 *) (arg0 + 0x48));
                arg0[0x25]             = 0;
            }
        }
        top = (s8) arg0[0x8a];
        if (top - n <= 0 && n - top < 4) {
            if ((s8) arg0[0x89] == n) {
                func_020519d8(6, 0, -1);
            } else {
                func_020519d8(5, 0, -1);
            }
            func_02108100(arg2, &data_02131ddc, func_020521e0(0x816));
            *arg1 = func_020512c0(*arg1, 0x80, (n - (s8) arg0[0x8a]) * 0x14 + 0x2e, arg2, 1);
        }
        arg0[0x26] = 0;
        arg0[0x27] = 0;
        if ((s8) arg0[0x89] < n) {
            arg0[0x27] = 1;
        }
        if ((s8) arg0[0x89] > 0) {
            arg0[0x26] = 1;
        }
    }
    if (arg0[0x8e] != 0) {
        *(s8 *) (arg0 + 0x89) = (s8) (*(s8 *) (arg0 + 0x89) + 1);
        if ((s32) * (s8 *) (arg0 + 0x89) >= (s32) (data_0213e2e0 + 1)) {
            *(s8 *) (arg0 + 0x89) = (s8) data_0213e2e0;
        }
        if ((s32) * (s8 *) (arg0 + 0x89) > (s32) (*(s8 *) (arg0 + 0x8a) + 3)) {
            (*(s8 *) (arg0 + 0x8a))++;
        }
        return;
    }
    if (arg0[0x8f] != 0) {
        s8 t;
        *(s8 *) (arg0 + 0x89) = (s8) (*(s8 *) (arg0 + 0x89) - 1);
        t                     = *(s8 *) (arg0 + 0x89);
        if ((s32) t >= (s32) (data_0213e2e0 + 1) || (s32) t < 0) {
            *(s8 *) (arg0 + 0x89) = 0;
        }
        if ((s32) * (s8 *) (arg0 + 0x89) < (s32) * (s8 *) (arg0 + 0x8a)) {
            (*(s8 *) (arg0 + 0x8a))--;
        }
        return;
    }
    if (arg0[0x90] == 0) {
        return;
    }
    if ((s8) arg0[0x89] == data_0213e2e0) {
        arg0[0x88]  = 0;
        arg0[0x861] = 1;
    }
}
