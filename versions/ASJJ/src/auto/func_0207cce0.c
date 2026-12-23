/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a;
    u8 b;
    u8 c;
} W4;

typedef struct {
    u16 a;
    u8 b;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} W4B;

void *func_0201e754(void *);
void func_02011090(u8 *, s32, s32, s32, s32);
void func_020117d8(u8 *, s32, void *, s32);
void func_02018ac4(void *);
void func_02001944(s32);
void func_02071e34(u8 *, s32, s32);
void func_02095a98(u8 *, u8 *);
void func_02011080(u8 *, u8 *, s32);
void func_0204811c(u8 *, s32, s32, s32, s32, s32);
void func_02001914(void);
extern s32 data_027e0000;
extern s32 data_0211fcdc[];
extern u8 *data_0213e0a8;
extern u8 *data_02139a84;
extern u8 *data_0213df5c;

static inline void Toggle(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SetState(u8 *e, u8 state) {
    u8 *obj;
    u8 *q;

    e[0x1A] = state;
    obj     = *(u8 **) (e + 0x24);
    if (obj == 0) {
        return;
    }
    q = *(u8 **) (obj + 0x130);
    if (q == 0) {
        return;
    }
    *(s32 *) (q + 8)   = 0;
    *(s32 *) (q + 0xC) = 0;
    func_02095a98(*(u8 **) (obj + 0x130), obj);
}

static inline void AddLevel(u8 *e, s32 n) {
    s32 v;
    u8 *p;

    v = *(s8 *) (e + 0x1C) + n;
    if (*(s32 *) (data_0213df5c + 0x70) == 2) {
        v += 1;
    }
    if (v < -0x64) {
        v = -0x64;
    } else if (v > 0x64) {
        v = 0x64;
    }
    *(s8 *) (e + 0x1C) = (s8) v;
    p                  = e + 0x1B;
    *p                 = 0;
    while (e[0x1B] < 6 && *(s8 *) (e + 0x1C) > data_0211fcdc[e[0x1B]]) {
        *p = *p + 1;
    }
}

void func_0207cce0(u8 *arg0) {
    u8 buf[0x1C];
    W4 w1;
    W4B w2;
    u8 i;
    u8 *obj;
    u8 *e;
    u8 *t;

    i = 0;
    do {
        e = arg0 + i * 0x4C;
        if (e[0xA41] != 0 && *(s32 *) (e + 0xA44) == 4 && *(u16 *) (e + 0xA3E) == *(s32 *) (data_0213e0a8 + 0xF4)) {
            if (*(u16 *) (e + 0xA48) != 0) {
                *(u16 *) (e + 0xA48) = (u16) (*(u16 *) (e + 0xA48) - 1);
                if (*(u16 *) (e + 0xA48) == 0) {
                    e[0xA41]    = 0;
                    arg0[0xD08] = 1;
                    Toggle();
                    obj = *(u8 **) (arg0 + *(u16 *) (e + 0xA3C) * 0x2C + 0x24);
                    if (obj != 0) {
                        func_0201e754(buf);
                        func_02011090(obj, 0, 0, 1, 0);
                        func_020117d8(obj, 5, buf, 0);
                        t                  = *(u8 **) (obj + 0x130);
                        *(s32 *) (t + 8)   = 0;
                        *(s32 *) (t + 0xC) = 0;
                        func_02095a98(*(u8 **) (obj + 0x130), obj);
                        func_02018ac4(buf);
                    }
                    Toggle();
                    t = *(u8 **) (data_02139a84 + 0xDA8);
                    func_02001944(0);
                    func_02071e34(t + 0x24, 0x967, 0x973);
                    SetState(arg0 + *(u16 *) (e + 0xA3C) * 0x2C, 5);
                    AddLevel(arg0 + *(u16 *) (e + 0xA3C) * 0x2C, 5);
                    func_02011080(*(u8 **) (data_0213e0a8 + 0xF8), obj, 0);
                    w2.b  = *(u16 *) (e + 0xA3C);
                    w2.f0 = 0;
                    w2.a  = 0x58;
                    w2.f1 = 0;
                    w2.f2 = 1;
                    w1.a  = 0x932;
                    w1.b  = 0;
                    w1.c  = 0;
                    func_0204811c(data_02139a84, 0xE, 1, *(s32 *) (data_0213e0a8 + 0xF8), *(s32 *) &w1, *(s32 *) &w2);
                    func_02001914();
                }
            }
        }
        i++;
    } while (i < 10);
}
