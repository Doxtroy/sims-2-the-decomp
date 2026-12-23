/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern u32 data_021429e8;
extern u32 data_021429ec;
void func_020daad4(void);

void *func_020daa8c(u32 arg0) {
    u32 lo = (u16) arg0;
    u32 hi = (u8) (arg0 >> 16);

    if (lo == 0 || hi == 0) {
        return 0;
    }
    data_021429e8 = lo;
    data_021429ec = hi;
    return (void *) func_020daad4;
}
