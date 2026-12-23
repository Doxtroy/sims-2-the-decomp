/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

extern "C" void func_02111cc4(char *begin, char *end, u32 size, void (*dtor)(void *));

/* C++ array runtime (new[]): writes the element count (and size) before the array, then runs the constructors. */
extern "C" void *func_02111bfc(void *mem, u32 count, u32 size, u32 padding, void (*ctor)(void *), void (*dtor)(void *)) {
    char *p = (char *) mem;

    if (padding != 0) {
        ((u32 *) (p + padding))[-1] = count;
        if (padding >= 8) {
            ((u32 *) (p + padding))[-2] = size;
        }
    }
    if (ctor != 0) {
        char *begin = p + padding;
        char *cur   = begin;

        if (dtor != 0) {
            try {
                for (; count > 0; count--) {
                    ctor(cur);
                    cur += size;
                }
            } catch (...) {
                func_02111cc4(begin, cur, size, dtor);
                throw;
            }
        } else {
            for (; count > 0; count--) {
                ctor(cur);
                cur += size;
            }
        }
    }
    return p + padding;
}
