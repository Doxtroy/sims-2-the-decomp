/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Bink Bink;

Bink *func_020dcc98(const char *name, u32 flags);

Bink *func_020dcc90(const char *name, u32 flags) {
    return func_020dcc98(name, flags | 0x4800000);
}
