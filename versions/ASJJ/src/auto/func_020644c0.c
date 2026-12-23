/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 func_0207354c(void *, s32);
void func_0209b648(void *);
void func_020d516c(s32, void *);
void func_020644c0(u8 *obj, u8 *arg) {
    u8 id;
    if (func_0207354c(obj + 0x4200, arg[0x19]) != 0 || *(s32 *) (obj + 0x4420 + arg[0x19] * 4) > *(s32 *) (obj + 0x4814)) {
        obj[0x4828] = 0x21;
        func_0209b648(arg);
        return;
    }
    id = arg[0x19];
    if (obj[0x4828] == id) {
        return;
    }
    if (id == 0x1c) {
        return;
    }
    if (id == 0x15) {
        return;
    }
    obj[0x4828] = id;
    func_020d516c(0xcc, arg);
}
