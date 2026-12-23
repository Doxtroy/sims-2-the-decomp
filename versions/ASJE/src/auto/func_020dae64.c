/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern u32 data_02142d88;
extern u32 data_02142d8c;
void func_020daeac(void);

void *func_020dae64(u32 arg0) {
    u32 lo = (u16) arg0;
    u32 hi = (u8) (arg0 >> 16);

    if (lo == 0 || hi == 0) {
        return 0;
    }
    data_02142d88 = lo;
    data_02142d8c = hi;
    return (void *) func_020daeac;
}
