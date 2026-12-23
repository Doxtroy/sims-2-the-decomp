/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213df5c[];
extern u8 data_02139a84[];
extern u8 data_0213e0a8[];

s32 func_0207365c(void *a);
void func_0205892c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 func_02085eb8(s32 a);
s32 func_020735bc(void *a);
s32 func_020775e8(void *a);
s32 func_0208aed4(s32 a);
s32 func_020524a8(s32 a);
void func_02050a80(s32 a);
u8 func_02063f64(void *a, s32 b);
void func_020269fc(void *a);
void func_020117e8(s32 a, s32 b, void *c, s32 d);
void func_0204811c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_02018ac4(void *a);

void func_0208c014(u8 *arg0, s32 arg1) {
    u8 obj[0x48];
    s32 t;

    if (arg0[0xD] == 0) {
        return;
    }
    if (func_0207365c(*(u8 **) data_0213df5c + 0x4200) != 0) {
        func_0205892c(*(s32 *) data_02139a84, 0x98C, -1, 0, 0, 1);
        return;
    }
    if (func_02085eb8(*(s32 *) data_0213e0a8) != 0) {
        func_0205892c(*(s32 *) data_02139a84, 0x98D, -1, 0, 0, 1);
        return;
    }
    if (func_020735bc(*(u8 **) data_0213df5c + 0x4200) != 0) {
        t = func_020775e8(*(u8 **) data_0213df5c + 0x2f80);
        func_02050a80(func_020524a8(*(u16 *) (func_0208aed4(t) + 8)));
        func_0205892c(*(s32 *) data_02139a84, 0x98F, -1, 0, 0, 1);
        return;
    }
    if (func_02063f64(*(u8 **) data_0213df5c + 0x4628, *(s32 *) (*(u8 **) data_0213e0a8 + 0xF4)) != 0) {
        func_0205892c(*(s32 *) data_02139a84, 0x98E, -1, 0, 0, 1);
        return;
    }
    func_020269fc(obj);
    func_020117e8(*(s32 *) (*(u8 **) data_0213e0a8 + 0xF8), 8, obj, 0);
    func_0204811c(*(s32 *) data_02139a84, 0x14, 1, 1, arg1, 0);
    func_02018ac4(obj);
}
