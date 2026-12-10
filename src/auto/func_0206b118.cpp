/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void *f7();
};

struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void *f6(void *);
};

struct T {
    u8 p0[0x6c];
    u8 *arr[4];
};

extern "C" {
void *func_0206addc(void *, void *);
void func_02067698(void *, u16, u16);
void func_0206a288(void *);
void func_0206a448(void *);
void *func_0204561c(void *);
extern void *data_02139fa4;

void func_0206b118(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r1;
    void *temp_r0_2;
    void *temp_r0_3;
    void *r;
    void *s;
    void **l;
    s32 i;

    switch (arg1) {
        case 1:
            ((T *) arg0)->arr[arg2][0x94] = 1;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                ((T *) arg0)->arr[i][0x94] = 1;
            }
            *(u8 *) ((u8 *) arg0 + 0x84)                   = 0;
            *(s32 *) (*(u8 **) ((u8 *) arg0 + 0xc) + 0x6c) = 2;
            break;
        case 3:
            r                                = ((VB *) ((u8 *) arg0 + 0x298))->f6(*(void **) ((u8 *) arg0 + 0x300));
            s                                = *(void **) ((u8 *) arg0 + 0x300);
            *(s32 *) ((u8 *) s + 4)          = 2;
            *(s32 *) ((u8 *) s + 8)          = 6;
            *(void **) ((u8 *) arg0 + 0x300) = func_0206addc(arg0, r);
            break;
        case 4:
            *(s32 *) (*(u8 **) ((u8 *) arg0 + 0xc) + 0x6c) = 0;
            if (*(s32 *) ((u8 *) data_02139fa4 + 8) == 0) {
                temp_r1 = *(void **) ((u8 *) arg0 + 0x300);
                if ((temp_r1 == NULL) || ((temp_r0_2 = *(void **) ((u8 *) (*(void **) temp_r1) + 0x130)) == NULL) ||
                    (*(s32 *) ((u8 *) temp_r1 + 4) == 2)) {
                    func_02067698(*(void **) ((u8 *) arg0 + 0xC), 0xFFFF, 0xFFFF);
                } else {
                    temp_r0_3 = ((VA *) temp_r0_2)->f7();
                    func_02067698(*(void **) ((u8 *) arg0 + 0xC), *(u16 *) ((u8 *) temp_r0_3 + 0xA),
                                  *(u16 *) ((u8 *) temp_r0_3 + 0xC));
                }
                func_0206a288(arg0);
                func_0206a448(arg0);
            } else {
                *(u8 *) ((u8 *) arg0 + 0x31D) = 1;
            }
            break;
        case 5:
            l = (void **) func_0204561c((u8 *) arg0 + 0x298);
            if (l != NULL) {
                do {
                    s = l[0];
                    if (s != *(void **) ((u8 *) arg0 + 0x300)) {
                        *(s32 *) ((u8 *) s + 4) = 2;
                        *(s32 *) ((u8 *) s + 8) = 6;
                    }
                    l = (void **) l[1];
                } while (l != NULL);
            }
            *(s32 *) (*(u8 **) ((u8 *) arg0 + 0xc) + 0x6c) = 1;
            if (*(s32 *) ((u8 *) data_02139fa4 + 8) == 0) {
                temp_r1 = *(void **) ((u8 *) arg0 + 0x300);
                if ((temp_r1 == NULL) || ((temp_r0_2 = *(void **) ((u8 *) (*(void **) temp_r1) + 0x130)) == NULL) ||
                    (*(s32 *) ((u8 *) temp_r1 + 4) == 2)) {
                    func_02067698(*(void **) ((u8 *) arg0 + 0xC), 0xFFFF, 0xFFFF);
                } else {
                    temp_r0_3 = ((VA *) temp_r0_2)->f7();
                    func_02067698(*(void **) ((u8 *) arg0 + 0xC), *(u16 *) ((u8 *) temp_r0_3 + 0xA),
                                  *(u16 *) ((u8 *) temp_r0_3 + 0xC));
                }
                func_0206a288(arg0);
                func_0206a448(arg0);
            } else {
                *(u8 *) ((u8 *) arg0 + 0x31D) = 1;
            }
            break;
        case 6:
            *(s32 *) (*(u8 **) ((u8 *) arg0 + 0xc) + 0x6c) = 2;
            break;
    }
    *(u8 *) ((u8 *) arg0 + 0x311) = *(s32 *) (*(u8 **) ((u8 *) arg0 + 0xc) + 0x6c) == 0;
}
}
