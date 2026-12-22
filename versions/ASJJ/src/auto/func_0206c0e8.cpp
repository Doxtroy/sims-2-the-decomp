/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual s32 f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {
void func_020d54a8(s32 a);
u16 func_020187e4(void *a);
s32 func_0206673c(void *a);
void func_0206c750(void *a);
extern s32 data_0213df5c;
extern u8 *data_0213e0a8;

void func_0206c0e8(u8 *arg0) {
    VA *obj;

    if (arg0[0x94] == 0) {
        return;
    }
    func_020d54a8(0x16A);
    if (*(u16 *) (arg0 + 0xA) == 0) {
        arg0 = *(u8 **) (arg0 + 0x90);
        if (*(s32 *) (arg0 + 0x74) > -1) {
            if (func_020187e4((u8 *) *(s32 *) (data_0213e0a8 + 0xF8) + 0xE0) != 7) {
                return;
            }
            ((VA *) *(VA **) (arg0 + *(s32 *) (arg0 + 0x74) * 4 + 0x40))->f3(*(s32 *) (arg0 + 0x74));
            return;
        }
        obj = *(VA **) ((u8 *) data_0213df5c + *(s32 *) (arg0 + 0xE0) * 4 + 0x4000 + 0x678);
        if (func_0206673c(obj) == 0) {
            return;
        }
        if (obj->f0() == 0) {
            return;
        }
        if (func_020187e4((u8 *) *(s32 *) (data_0213e0a8 + 0xF8) + 0xE0) != 7) {
            return;
        }
        obj->f1();
        return;
    }
    func_0206c750(*(void **) (arg0 + 0x90));
}
}
