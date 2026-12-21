/* compiler: 1.2/sp2p3 */
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
struct F {
    s32 v;
    F() {}
};
typedef struct {
    void *vt;
    s32 ref;
    F a, b, c, d;
} Obj;

extern "C" void *func_0204688c(s32, s32, s32);
extern "C" u8 data_0212ff9c[];
extern "C" u8 data_0212ff6c[];

static inline void Init(Obj *o, F a, F b, F c, F d) {
    o->vt  = data_0212ff9c;
    o->ref = 1;
    o->vt  = data_0212ff6c;
    o->a   = a;
    o->b   = b;
    o->c   = c;
    o->d   = d;
}

extern "C" void func_02017380(void *arg0, F a, F b, F c, F d) {
    Obj *temp_r0;
    Obj *temp_r0_2;

    temp_r0 = *(Obj **) ((u8 *) arg0 + 0x74);
    if (temp_r0 != NULL) {
        temp_r0->ref = temp_r0->ref - 1;
        if ((temp_r0->ref == 0) && (temp_r0 != NULL)) {
            ((VA *) temp_r0)->f1();
        }
    }
    temp_r0_2 = (Obj *) func_0204688c(0x18, 0, 4);
    if (temp_r0_2 != NULL) {
        Init(temp_r0_2, a, b, c, d);
    }
    *(Obj **) ((u8 *) arg0 + 0x74) = temp_r0_2;
}
