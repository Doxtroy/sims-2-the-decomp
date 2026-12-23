/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern void *data_02142ec8;
extern void *data_02142ecc;

void func_020de854(void *a, void *b) {
    data_02142ec8 = a;
    data_02142ecc = b;
}
