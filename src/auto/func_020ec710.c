#include "m2c.h"

typedef struct Func020ec710Hdr {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func020ec710Hdr;

s32 func_020ec710(void *arg0) {
    return ((Func020ec710Hdr *) arg0 - 1)->unk_00;
}
