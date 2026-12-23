/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Bink Bink;

Bink *func_020dd1ac(const char *name, u32 flags);

Bink *func_020dd1a4(const char *name, u32 flags) {
    return func_020dd1ac(name, flags | 0x4800000);
}
