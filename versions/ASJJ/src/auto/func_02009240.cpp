/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VO {
    virtual void f0(s32 *p);
    virtual void f1(s32 *p);
    virtual void f2(s32 *p);
    virtual void f3(s32 *p);
    virtual void f4(s32 *p);
    virtual void f5(s32 *p);
};

extern "C" {
extern u8 *data_0213df5c;
s32 func_02081e40(void *, s32, s32);
u16 func_02045620(void *);
s32 **func_02045584(void *, s32);
s32 func_0204ca7c(u16);
s32 func_0204cbc0(s32, u16);

void func_02009240(u8 *a) {
    s32 j;
    u8 n0;
    u8 n1;
    s32 *it2;
    s32 t;
    s32 i;
    s32 *it1;
    s32 k;
    s32 *it3;
    if (func_02081e40(data_0213df5c + 0x21e4, 0x86a, -1) == 0 || a[0x2f2] != 0) {
        if (func_02045620(a + 0x24) <= 1) {
            return;
        }
        for (i = 0; i < 300; i++) {
            it1 = *func_02045584(a + 0x24, func_0204ca7c((u16) (func_02045620(a + 0x24) - 1)));
            ((VO *) (a + 0x24))->f3(it1);
            ((VO *) (a + 0x24))->f2(it1);
        }
        return;
    }
    if (func_02045620(a + 0x24) <= 1) {
        return;
    }
    n0 = 0;
    n1 = 0;
    for (j = 0; j < func_02045620(a + 0x24); j++) {
        it2 = *func_02045584(a + 0x24, j);
        t   = *it2;
        if (t == 0 && n0 < 5) {
            n0++;
            ((VO *) (a + 0x24))->f3(it2);
            ((VO *) (a + 0x24))->f5(it2);
            j--;
        } else if (t == 1 && n1 < 3) {
            n1++;
            ((VO *) (a + 0x24))->f3(it2);
            ((VO *) (a + 0x24))->f5(it2);
            j--;
        }
    }
    for (k = 0; k < 300; k++) {
        it3 = *func_02045584(a + 0x24, func_0204cbc0(9, (u16) (func_02045620(a + 0x24) - 1)));
        ((VO *) (a + 0x24))->f3(it3);
        ((VO *) (a + 0x24))->f2(it3);
    }
}
}
