/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[0x20];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    u8 p0[0x3c];
    C ch[0x40];
} G;

typedef struct {
    u8 p0[3];
    u8 f3[3];
    s8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
} P;

extern G *data_021424d4;
void func_020d2720(u8, s32);

void func_020a9788(u8 *s, P *p) {
    s32 i;
    C *ch;
    u32 idx;

    while (*s != 10) {
        switch (*s) {
            case 1:
                if (s[1] == 13) {
                    p->f3[p->f8] = 13;
                    if (p->f9 == 0) {
                        idx     = p->f8 + 0x20;
                        ch      = &data_021424d4->ch[idx];
                        ch->f0  = 0x7f;
                        ch->f1  = 0;
                        ch->f22 = 1;
                        func_020d2720(idx, 0);
                    }
                } else {
                    if (p->f9 != 0) {
                        p->f8++;
                        if (p->f8 >= 3) {
                            p->f8 = 0;
                        }
                    }
                    p->f3[p->f8] = s[1];
                    idx          = p->f8 + 0x20;
                    {
                        u8 n    = s[1] + 0x3c + p->f6 * 12;
                        u8 v    = p->f7;
                        ch      = &data_021424d4->ch[idx];
                        ch->f0  = n;
                        ch->f1  = v;
                        ch->f22 = 1;
                        if (v != 0) {
                            ch->f22 |= 2;
                        }
                    }
                    func_020d2720(idx, 0);
                }
                break;
            case 2:
                if (p->f6 == 0) {
                    p->f6 = 1;
                } else {
                    p->f6 = 0;
                }
                break;
            case 3:
                if (p->f6 == 0) {
                    p->f6 = -1;
                } else {
                    p->f6 = 0;
                }
                break;
            case 9:
                p->f9 ^= 1;
                if (p->f9 == 0) {
                    for (i = 0; i < 3; i++) {
                        if (p->f3[i] == 13) {
                            idx     = i + 0x20;
                            ch      = &data_021424d4->ch[idx];
                            ch->f0  = 0x7f;
                            ch->f1  = 0;
                            ch->f22 = 1;
                            func_020d2720(idx, 0);
                        }
                    }
                }
                break;
        }
        s += 2;
    }
}
