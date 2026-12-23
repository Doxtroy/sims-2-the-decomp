#include "m2c.h"

typedef struct Func020187ecData {
    u8 unk_00[0x10];
    u16 unk_10;
} Func020187ecData;

typedef struct Func020187ecObj {
    u8 unk_00[8];
    Func020187ecData **unk_08;
} Func020187ecObj;

u16 func_020187ec(void *arg0) {
    Func020187ecData **handle;
    u16 result;

    handle = ((Func020187ecObj *) arg0)->unk_08;
    result = 0;
    if (handle != NULL) {
        result = (*handle)->unk_10;
    }
    return result;
}
