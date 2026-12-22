/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_01ffabc8(s32, s32, s32);
void func_02018af0(void *, s32, s32, s32);
void *func_02045630(void *);
void *func_020468a0(s32, s32, s32);
void *func_0209a650(void *, void *, u16);
void func_0208b2c0(void *, s32);
void func_0205892c(s32, s32, s32, s32, s32, s32);
void func_0208b280(void *);
void func_0208b244(void *);
s32 func_0208b640(void *, s32);
extern s32 data_02139a84;
extern void *data_0213e0a8;
extern s32 data_027e0000;
extern u8 data_027e0014[];

s32 func_02099ff8(void *arg0, s32 arg1) {
    u8 *p = (u8 *) arg0;
    void **n;
    u8 *e;
    void *o;
    void *m;
    s32 i;
    s32 v;
    u8 *t;

    switch (*(u8 *) (p + arg1 + 0x10)) {
        case 0x22:
            if (*(s32 *) (*(u8 **) (p + 4) + 0x134) == 0) {
                p[0x5a] = 1;
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                *(u8 **) (*(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8) + 0x134) = *(u8 **) (p + 4);
                *(u8 **) (*(u8 **) (p + 4) + 0x134)                          = *(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8);
                func_02018af0(*(u8 **) (p + 4) + 0x128, 0x4F, *(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8), 2);
                for (n = (void **) func_02045630(data_027e0014 + data_027e0000 * 0x34); n != NULL; n = (void **) n[1]) {
                    e = (u8 *) n[0];
                    if (e != *(u8 **) (p + 4) && *(u16 *) (e + 0xC) == 0xB && *(u16 *) (e + 0xA) == 0x68) {
                        func_02018af0(e + 0x128, 0x53, *(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8), 2);
                        o = *(void **) (e + 0x130);
                        if (o != NULL) {
                            if (o != NULL) {
                                (*(void (**)(void *))(*(u8 **) o + 4))(o);
                            }
                            m = func_020468a0(0x5C, 0, 4);
                            if (m != NULL) {
                                m = func_0209a650(m, e, *(u16 *) (e + 0xA));
                            }
                            *(void **) (e + 0x130) = m;
                        }
                    }
                }
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_0208b2c0(arg0, 0x22);
                i = *(s32 *) (p + 8);
                if (i > 0) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > 0);
                }
                p[0x10]            = 0x23;
                *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
                *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
                i                  = *(s32 *) (p + 8);
                if (i > 0) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > 0);
                }
                p[0x10]            = 0x51;
                *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
                *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
                return 4;
            }
            func_0205892c(data_02139a84, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x23:
            if (*(s32 *) (*(u8 **) (p + 4) + 0x134) == 0) {
                p[0x5a] = 0;
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                *(u8 **) (*(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8) + 0x134) = *(u8 **) (p + 4);
                *(u8 **) (*(u8 **) (p + 4) + 0x134)                          = *(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8);
                func_02018af0(*(u8 **) (p + 4) + 0x128, 0x50, *(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8), 2);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_0208b2c0(arg0, 0x23);
                func_0208b2c0(arg0, 0x51);
                i = *(s32 *) (p + 8);
                if (i > 0) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > 0);
                }
                p[0x10]            = 0x22;
                *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
                *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
                return 4;
            }
            func_0205892c(data_02139a84, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x51:
            if (*(s32 *) (*(u8 **) (p + 4) + 0x134) == 0) {
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                *(u8 **) (*(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8) + 0x134) = *(u8 **) (p + 4);
                *(u8 **) (*(u8 **) (p + 4) + 0x134)                          = *(u8 **) (*(u8 **) &data_0213e0a8 + 0xF8);
                func_02018af0(*(u8 **) (p + 4) + 0x128, 0x51, *(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8), 2);
                if (data_027e0000 == 0) {
                    data_027e0000 = 1;
                } else {
                    data_027e0000 = 0;
                }
                func_0208b280(arg0);
                i = *(s32 *) (p + 8);
                if (i > *(s32 *) (p + 0xC)) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > *(s32 *) (p + 0xC));
                }
                t                  = p + *(s32 *) (p + 0xC);
                t[0x10]            = 0xC;
                *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
                *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
                i                  = *(s32 *) (p + 8);
                if (i > *(s32 *) (p + 0xC)) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > *(s32 *) (p + 0xC));
                }
                t                  = p + *(s32 *) (p + 0xC);
                t[0x10]            = 0x5B;
                *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
                *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
                return 5;
            }
            func_0205892c(data_02139a84, 0xA1A, -1, 0, 0, 1);
            return 0;
        case 0x5B:
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_02018af0(*(u8 **) (p + 4) + 0x128, 0x59, *(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8), 2);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            return 5;
        case 0xC:
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_01ffabc8(*(s32 *) (*(u8 **) &data_0213e0a8 + 0xF8) + 0xE0, 8, 0);
            if (data_027e0000 == 0) {
                data_027e0000 = 1;
            } else {
                data_027e0000 = 0;
            }
            func_0208b244(arg0);
            return 4;
        default:
            return func_0208b640(arg0, arg1);
    }
}
