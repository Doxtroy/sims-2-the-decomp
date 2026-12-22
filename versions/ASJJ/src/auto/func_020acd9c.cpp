/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void func_02046830(void *);

extern "C" void func_020acd9c(u8 *arg0) {
    s32 i;
    u8 *obj;

    for (i = 0; i < 4; i++) {
        obj = (*(u8 ***) (arg0 + 0x10c))[i];
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
    }
    for (i = 0; i < 3; i++) {
        obj = (*(u8 ***) (arg0 + 0x110))[i];
        if (obj != NULL) {
            ((VA *) obj)->f1();
        }
    }
    func_02046830(*(void **) (arg0 + 0x10c));
    func_02046830(*(void **) (arg0 + 0x110));
    if (*(void **) (arg0 + 0x148) != NULL) {
        func_02046830(*(void **) (arg0 + 0x148));
    }
}
