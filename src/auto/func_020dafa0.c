/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern u32 data_02142ec8;
extern u32 data_02142ecc;
void func_020dafe8(void);

void *func_020dafa0(u32 arg0) {
    u32 lo = (u16) arg0;
    u32 hi = (u8) (arg0 >> 16);

    if (lo == 0 || hi == 0) {
        return 0;
    }
    data_02142ec8 = lo;
    data_02142ecc = hi;
    return (void *) func_020dafe8;
}
