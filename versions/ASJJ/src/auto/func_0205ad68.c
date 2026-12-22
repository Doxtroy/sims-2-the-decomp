/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02050acc();
s32 func_0205134c();
s32 func_02051464();
u8 *func_02051720();
void func_02051a84();
void func_02051b54();
s32 func_020524a8();
void func_0208265c();
s32 func_020d4ac8();
s32 func_020d54a8();
void func_02107d28();
void func_0210a188();
extern u8 data_02131a0c;
extern u8 data_0213df54;
extern u8 *data_0213df5c;

void func_0205ad68(u8 *arg0, s32 *arg1, u8 *arg2) {
    u8 buf1[32];
    u8 buf2[32];
    s32 sp1C;
    u8 *sp20;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u8 *spC;
    u8 *q;
    u32 k;
    u8 *e;
    s8 t;
    s8 t1;
    s8 t2;
    s32 w;
    u8 *p;
    u8 n;

    spC = arg2;
    if (arg0[0x861] != 0) {
        t = *(s8 *) (arg0 + 0x8a);
        if (t <= 0 && t < 4) {
            if (*(s8 *) (arg0 + 0x89) == 0) {
                func_02051b54(6, 0, -1);
            } else {
                func_02051b54(5, 0, -1);
            }
            func_0210a188(spC, func_020524a8(*(u16 *) (arg0 + 0x864) + 0x143));
            *arg1 = func_0205134c(*arg1, 0x80, (0 - *(s8 *) (arg0 + 0x8a)) * 0x14 + 0x2e, spC, 1);
        }
        sp1C = 0x7fffffff;
        e    = data_0213df5c + 0x21e4 + *(u16 *) (arg0 + 0x864) * 0x2c;
        k    = e[0x1a];
        if (k > 4) {
            k = 0;
        }
        w = *(s32 *) (e + 4) + 0x43;
        func_0210a188(buf1, func_020524a8(k + 0x826));
        func_0210a188(buf2, func_020524a8(w));
        func_02050acc(buf1, 0);
        func_02050acc(buf2, 1);
        w = 0x824;
        e = data_0213df5c + 0x21e4 + *(u16 *) (arg0 + 0x864) * 0x2c;
        if (*(s32 *) (e + 0x10) == 0 || *(s32 *) (e + 4) == 0x21) {
            func_02050acc(data_0213df5c + 0x53, 0);
            w = 0x825;
        }
        func_02051a84(func_020524a8(w), spC);
        q = spC;
        while (q != 0 && *q != 0) {
            q = func_02051720(q, 0xaa);
        }
        p = spC;
        n = 1;
        if (*spC != 0) {
            sp10 = 5;
            sp14 = 1;
            sp18 = 0x80;
            do {
                t1 = *(s8 *) (arg0 + 0x8a);
                if (t1 - n <= 0 && n - t1 < 4) {
                    if (*(s8 *) (arg0 + 0x89) == n) {
                        func_02051b54(6, 0, -1);
                    } else {
                        func_02051b54(sp10, 0, -1);
                    }
                    sp20  = p;
                    *arg1 = func_02051464(*arg1, sp18, (n - *(s8 *) (arg0 + 0x8a)) * 0x14 + 0x2e, 0xaa, &sp20, sp14, &sp1C);
                    p     = sp20;
                } else {
                    p = func_02051720(p, 0xaa);
                }
                n += 1;
            } while (*p != 0);
        }
        data_0213df54 = n;
        if (arg0[0x25] != 0 && func_020d4ac8(*(s32 *) (arg0 + 0x4c)) == 0) {
            func_0208265c(data_0213df5c + 0x21e4 + *(u16 *) (arg0 + 0x864) * 0x2c, 2);
            *(s32 *) (arg0 + 0x4c) = func_020d54a8();
            arg0[0x25]             = 0;
        }
        t2 = *(s8 *) (arg0 + 0x8a);
        if (t2 - n <= 0 && n - t2 < 4) {
            if (*(s8 *) (arg0 + 0x89) == n) {
                func_02051b54(6, 0, -1);
            } else {
                func_02051b54(5, 0, -1);
            }
            func_02107d28(spC, &data_02131a0c, func_020524a8(0x816));
            *arg1 = func_0205134c(*arg1, 0x80, (n - *(s8 *) (arg0 + 0x8a)) * 0x14 + 0x2e, spC, 1);
        }
        arg0[0x26] = 0;
        arg0[0x27] = 0;
        if (*(s8 *) (arg0 + 0x89) < n) {
            arg0[0x27] = 1;
        }
        if (*(s8 *) (arg0 + 0x89) > 0) {
            arg0[0x26] = 1;
        }
    }
    if (arg0[0x8e] != 0) {
        *(s8 *) (arg0 + 0x89) = *(s8 *) (arg0 + 0x89) + 1;
        if (*(s8 *) (arg0 + 0x89) >= data_0213df54 + 1) {
            *(s8 *) (arg0 + 0x89) = data_0213df54;
        }
        if ((s32) * (s8 *) (arg0 + 0x89) > (s32) (*(s8 *) (arg0 + 0x8a) + 3)) {
            (*(s8 *) (arg0 + 0x8a))++;
        }
    } else if (arg0[0x8f] != 0) {
        *(s8 *) (arg0 + 0x89) = *(s8 *) (arg0 + 0x89) - 1;
        t                     = *(s8 *) (arg0 + 0x89);
        if (t >= data_0213df54 + 1 || t < 0) {
            *(s8 *) (arg0 + 0x89) = 0;
        }
        if ((s32) * (s8 *) (arg0 + 0x89) < (s32) * (s8 *) (arg0 + 0x8a)) {
            (*(s8 *) (arg0 + 0x8a))--;
        }
    }
    if (arg0[0x90] == 0) {
        return;
    }
    if (*(s8 *) (arg0 + 0x89) != data_0213df54) {
        return;
    }
    *(s8 *) (arg0 + 0x88)   = 7;
    *(s8 *) (arg0 + 0x86c)  = 0;
    *(s8 *) (arg0 + 0x86d)  = 0;
    *(s8 *) (arg0 + 0x86e)  = 0;
    *(s32 *) (arg0 + 0x870) = 0x3f;
}
