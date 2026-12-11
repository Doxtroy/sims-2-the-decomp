/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* OS_GetInitArenaHi. SDK_SYS_STACKSIZE (0x400) and SDK_IRQ_STACKSIZE (0x800) are absolute linker symbols
   from config/eu/arm9/lcf_symbols.txt; the pool loads them, so the compiler cannot fold the tests. */
extern s32 func_020fa93c(void);
extern s32 data_0214623c;
extern s32 data_027e0000;
extern void SDK_SYS_STACKSIZE(void);
extern void SDK_IRQ_STACKSIZE(void);

void *func_020fb03c(s32 id) {
    switch (id) {
        case 0:
            return (void *) 0x023e0000;
        case 2:
            if (!data_0214623c || (func_020fa93c() & 3) == 1) {
                return (void *) 0;
            } else {
                return (void *) 0x02700000;
            }
        case 3:
            return (void *) 0x02000000;
        case 4: {
            u32 irqStackLo = (u32) &data_027e0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE;
            u32 sysStackLo;

            if (!(s32) SDK_SYS_STACKSIZE) {
                sysStackLo = (u32) &data_027e0000;
                if (sysStackLo < 0x027e20e0) {
                    sysStackLo = 0x027e20e0;
                }
            } else if ((s32) SDK_SYS_STACKSIZE < 0) {
                sysStackLo = (u32) &data_027e0000 - (s32) SDK_SYS_STACKSIZE;
            } else {
                sysStackLo = irqStackLo - (s32) SDK_SYS_STACKSIZE;
            }
            return (void *) sysStackLo;
        }
        case 5:
            return (void *) 0x027ff800;
        case 6:
            return (void *) 0x037f8000;
    }
    return 0;
}
