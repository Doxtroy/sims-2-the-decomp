/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

namespace std {
    void terminate();
}

/* C++ array runtime: runs the destructor over an array; if one throws, the rest are destroyed and it is thrown again. */
extern "C" void func_02111a84(void *array, u32 count, u32 size, void (*dtor)(void *)) {
    if (dtor != 0) {
        char *p = (char *) array + count * size;

        try {
            for (; count > 0; count--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            try {
                while (--count > 0) {
                    p -= size;
                    dtor(p);
                }
            } catch (...) {
                std::terminate();
            }
            throw;
        }
    }
}
