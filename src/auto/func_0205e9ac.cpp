/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u32 w[4];
} Sub;

typedef struct {
    u8 r, g, b, a;
} Col;

typedef struct {
    u32 v;
} W;

typedef struct {
    W f0;
    Sub s;
    Col c;
    u32 f18;
    u16 f1c;
    u8 flag;
    u8 f1f;
    u32 f20;
} Elem;

typedef struct {
    u8 pad[8];
    Elem e[10];
} List;

extern "C" void func_0205e9ac(List *l, u8 idx) {
    u8 next;
    Elem tmp;

    l->e[idx].flag = 0;
    if (idx >= 9) {
        return;
    }
    next = idx + 1;
    if (l->e[next].flag != 1) {
        return;
    }
    do {
        tmp        = l->e[next];
        l->e[next] = l->e[idx];
        l->e[idx]  = tmp;
        idx++;
        next++;
    } while (l->e[next].flag == 1);
}
