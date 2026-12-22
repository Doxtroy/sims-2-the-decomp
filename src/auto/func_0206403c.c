/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0206403CObj {
    u8 unk_00[0xC];
    s32 unk_0C[7];
} Func0206403CObj;

Func0206403CObj *func_0206403c(Func0206403CObj *o) {
    s32 *p = o->unk_0C;
    do {
        *p++ = 0x80000000;
    } while (p != o->unk_0C + 7);
    return o;
}
