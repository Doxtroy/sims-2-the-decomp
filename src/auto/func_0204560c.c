#include "m2c.h"

typedef struct Func0204560cObj {
    u8 unk_00[0x2A];
    u16 unk_2A;
} Func0204560cObj;

u16 func_0204560c(void *arg0) {
    return ((Func0204560cObj *) arg0)->unk_2A;
}
