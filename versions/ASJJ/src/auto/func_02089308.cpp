/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

extern "C" void func_020891ec(void *arg0, u8 *arg1);

extern "C" void func_02089308(u8 *p, u8 *s) {
    u32 c;

    while (p[0xCC] != 0) {
        if (p[0xCC] != 0) {
            p[0xCC]--;
            if (*(V **) (p + p[0xCC] * 4 + 0x18) != 0) {
                (*(V **) (p + p[0xCC] * 4 + 0x18))->f1();
            }
            *(V **) (p + p[0xCC] * 4 + 0x18) = 0;
            *(s16 *) (p + 0x82) -= (p + p[0xCC])[0xBC];
            *(u16 *) (p + p[0xCC] * 2 + 0x5C) = 0;
        }
    }
    while (*s != 0) {
        c = s[0] | s[1] << 8;
        func_020891ec(p, (u8 *) &c);
        s += 2;
    }
}
