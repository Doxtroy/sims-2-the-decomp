/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

extern "C" void func_02111cc4(char *begin, char *end, u32 size, void (*dtor)(void *));

/* C++ array runtime: runs the constructor over an array; if one throws, the ones already built are destroyed. */
extern "C" void func_02111b30(void *array, u32 count, u32 size, void (*ctor)(void *), void (*dtor)(void *)) {
    char *p = (char *) array;

    if (ctor != 0) {
        if (dtor != 0) {
            char *cur;

            try {
                for (cur = p; count > 0; count--) {
                    ctor(cur);
                    cur += size;
                }
            } catch (...) {
                func_02111cc4(p, cur, size, dtor);
                throw;
            }
        } else {
            for (; count > 0; count--) {
                ctor(p);
                p += size;
            }
        }
    }
}
