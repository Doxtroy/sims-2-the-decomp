/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern void *data_02142b28;
extern void *data_02142b2c;

void func_020de47c(void *a, void *b) {
    data_02142b28 = a;
    data_02142b2c = b;
}
