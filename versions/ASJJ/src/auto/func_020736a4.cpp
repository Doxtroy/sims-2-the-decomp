/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

struct E {
    u8 id;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
};

struct Slot {
    E e[14];
    s32 n[7];
    s32 cnt;
};

struct Info {
    u8 unk_0[0x2c];
    s32 kind;
};

extern "C" {
extern u8 data_0212f8e8[];
extern u8 data_0213229c[];
VA *func_0208c238(s32, s32);
Info *func_02111d30(VA *, u8 *, u8 *, s32);

void func_020736a4(Slot *p) {
    s32 i;
    s32 j;
    s32 c;
    s32 zj, zarg;

    VA *r7;
    s32 r6;
    s32 k2;
    E *base;
    E *src;
    Info *o;

    zj   = 0;
    zarg = zj;
    for (i = zj; i < 6; i++) {
        j = zj;
        if (p->cnt > 0) {
            do {
                c = p->e[j].id;
                switch (c) {
                    case 0x6b:
                    case 0x6d:
                    case 0x6f:
                    case 0x71:
                    case 0x73:
                    case 0x75:
                    case 0x77:
                    case 0x79:
                    case 0x7b:
                    case 0x7d:
                    case 0x7f:
                    case 0xba:
                    case 0xbc:
                    case 0xbe:
                    case 0xc0:
                    case 0xc2:
                    case 0xc4:
                    case 0xc6:
                    case 0xc8:
                    case 0xca:
                    case 0xcc:
                    case 0xce:
                    case 0xd0:
                    case 0xd2:
                    case 0xd4:
                    case 0xd6:
                    case 0xd8:
                    case 0xda:
                    case 0xdc:
                    case 0xde:
                    case 0xe0:
                    case 0xe2:
                    case 0xe4:
                    case 0xe6:
                    case 0xe8:
                        p->e[j].id--;
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                        r7 = func_0208c238(c, zarg);
                        o  = (Info *) r7;
                        if (r7 != 0) {
                            o = func_02111d30(r7, data_0212f8e8, data_0213229c, -1);
                        }
                        r6 = o->kind;
                        if (r7 != 0) {
                            r7->f1();
                        }
                        k2 = j;
                        if (j < p->cnt - 1) {
                            base = &p->e[j];
                            do {
                                k2++;
                                src   = &p->e[(u32) k2];
                                *base = *src;
                                base++;
                            } while (k2 < p->cnt - 1);
                        }
                        p->n[r6]--;
                        j--;
                        p->cnt--;
                        break;
                    default:
                        break;
                }
                j++;
            } while (j < p->cnt);
        }
        p++;
    }
}
}
