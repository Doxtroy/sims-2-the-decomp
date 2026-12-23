/* compiler: 1.2/sp2p3 -Cpp_exceptions on */
#include "m2c.h"

namespace std {
    void terminate();
}

/* C++ array runtime: destroys the objects already built, last one first, when a constructor throws. */
extern "C" void func_02111cc4(char *begin, char *end, u32 size, void (*dtor)(void *)) {
    try {
        while (end > begin) {
            end -= size;
            dtor(end);
        }
    } catch (...) {
        std::terminate();
    }
}
