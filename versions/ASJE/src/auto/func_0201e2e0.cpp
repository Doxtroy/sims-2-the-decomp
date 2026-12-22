/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {

void func_02018734(void *, void *, void *);
void func_02018ad0(void *);
void func_02018aa0(void *, s32);
void func_020117d8(void *, s32, void *, void *);
void func_020117e8(void *, s32, void *, void *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02018acc(void *);
void func_0202bd78(void *);
void func_02025154(void *);
void func_02025a5c(void *);
void func_02019498(void *);
void func_02026190(void *);
void func_02028888(void *);
void func_020248f4(void *);
void func_0202693c(void *);
void func_0202110c(void *);
s32 func_0207303c(void *);
s32 func_020645cc(void *, s32);
s32 func_0208272c(void *, s32);
void *func_02046814(s32, s32, s32);
void *func_02014c30(void *, s32);
extern u32 data_02130464;
extern u8 *data_0213e2f4;
extern u8 *data_0213e440;

typedef struct {
    void (*f0)(void);
    void (*f4)(void);
    void (*f8)(void);
    void (*fc)(void *, s32);
} Vt;

typedef struct {
    Vt *vt;
    u8 *unk_4;
    u8 unk_8[8];
    s16 unk_10;
    u8 unk_12[6];
    u8 m[0x10];
    u8 unk_28;
    u8 unk_29[3];
    s32 unk_2c;
    s32 unk_30;
    u8 unk_34;
} Obj;

typedef struct {
    u8 unk_0[0x10];
    u8 unk_10;
    u8 unk_11[7];
    s32 unk_18;
} Msg1c;

typedef struct {
    u8 unk_0[0x1c];
    s16 unk_1c;
    u8 unk_1e[0x12];
    s16 unk_30;
    u8 unk_32[0xa];
    s32 unk_3c;
    u8 unk_40[0xc];
} Msg40;

void *func_0201e2e0(Obj *a, u8 *b) {
    u8 *m;

    func_02018734(a, b, a->m);
    m     = a->m;
    a->vt = (Vt *) &data_02130464;
    func_02018ad0(m);
    func_02018aa0(m, 5);
    ((Msg1c *) m)->unk_10 = 1;
    ((Msg1c *) m)->unk_18 = 9;
    *(s32 *) (m + 0x14)   = ((Msg1c *) m)->unk_18;
    a->unk_10             = 5;
    ((VA *) a)->f3(*(s32 *) (b + 4));
    switch (*(u16 *) (a->unk_4 + 0xa)) {
        case 0: {
            u32 s[4];
            func_0202bd78(s);
            func_020117d8(a->unk_4, 0x1c, s, a);
            func_02018acc(s);
            break;
        }
        case 53:
        case 54: {
            u32 s[7];
            func_02025154(s);
            func_020117d8(a->unk_4, 0x2a, s, a);
            func_02018acc(s);
            break;
        }
        case 55: {
            u32 s[7];
            func_02025a5c(s);
            func_020117d8(a->unk_4, 0x2b, s, a);
            func_02018acc(s);
            break;
        }
        case 42:
        case 43: {
            Msg1c s;
            func_02019498(&s);
            s.unk_18 = 4;
            s.unk_10 = 0;
            func_02011090(a->unk_4, 0, 0, 1, 0);
            func_020117e8(a->unk_4, 1, &s, a);
            func_02018acc(&s);
            break;
        }
        case 56: {
            u32 s[7];
            func_02026190(s);
            func_020117d8(a->unk_4, 0x4b, s, a);
            func_02018acc(s);
            break;
        }
        case 41:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 51:
        case 52: {
            u32 s[4];
            func_02028888(s);
            func_020117d8(a->unk_4, 0x1d, s, a);
            func_02018acc(s);
            break;
        }
        case 1:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 40: {
            u32 s[4];
            func_020248f4(s);
            func_020117d8(a->unk_4, 0x2f, s, a);
            func_02018acc(s);
            break;
        }
        case 13: {
            u32 s[7];
            if (func_0207303c(data_0213e2f4 + 0x41f8) == 0 && func_020645cc(data_0213e2f4, 0x26) != 0) {
                Msg40 m;
                func_0202693c(&m);
                m.unk_30 = 0xb3;
                m.unk_1c = 0;
                m.unk_3c = func_0208272c(data_0213e2f4 + 0x21dc + *(u16 *) (a->unk_4 + 0xa) * 0x2c, 10);
                func_020117d8(a->unk_4, 8, &m, a);
                func_02018acc(&m);
            } else {
                func_0202110c(s);
                func_020117d8(a->unk_4, 0xc, s, a);
                func_02018acc(s);
            }
            break;
        }
        case 23: {
            s32 v = *(s32 *) (data_0213e440 + 0xf4);
            if (v >= 0x16 && v <= 0x17) {
                void *p = func_02046814(0x214, 0, 4);
                if (p != 0) {
                    p = func_02014c30(p, 0x11f);
                }
                *(void **) (a->unk_4 + 0x1c) = p;
                func_02011090(a->unk_4, 0xc4, 1, 1, 0);
                break;
            }
        }
        default: {
            u32 s[7];
            func_0202110c(s);
            func_020117d8(a->unk_4, 0xc, s, a);
            func_02018acc(s);
            break;
        }
    }
    a->unk_34 = 0;
    return a;
}
}
