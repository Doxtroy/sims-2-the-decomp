/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

namespace std {
    void terminate();
}

/* C++ array runtime: runs the destructor over an array, last object first; an exception ends the program. */
extern "C" void func_02111de4(void *array, u32 count, u32 size, void (*dtor)(void *)) {
    if (dtor != 0) {
        try {
            char *p = (char *) array + count * size;

            for (; count > 0; count--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            std::terminate();
        }
    }
}
