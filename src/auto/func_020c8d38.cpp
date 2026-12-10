/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Alloc {};

struct Sub {
    u32 a[0x30];
};

struct T {
    Sub s;
    u32 w;
};

struct Vec {
    T *data;
    u32 size;
    u32 cap;
};

struct Buf {
    T *data;
    u32 size;
    u32 cap;
    u32 *alloc;
    u32 start;
};

extern "C" {
void func_020c9080(void);
void func_020c90f8(Buf *b, u32 cap, Alloc a);
Buf *func_020c90ac(Buf *b);
}

static inline const u32 &Max(const u32 &a, const u32 &b) {
    return a < b ? b : a;
}

static inline u32 Recommend(Vec *v, u32 n) {
    u32 cap = v->cap;
    if (n > 0x14e5e0a - cap) {
        func_020c9080();
    }
    if (cap < 0x6f74ae) {
        u32 g = (cap + 1) * 3 / 5;
        return cap + Max(g, n);
    }
    if (cap < 0xdee95c) {
        u32 g = (cap + 1) >> 1;
        return cap + Max(g, n);
    }
    return 0x14e5e0a;
}

inline void *operator new(__typeof__(sizeof(0)), void *p) {
    return p;
}

static inline void Allocate(Buf *b, u32 cap, Alloc a) {
    func_020c90f8(b, cap, a);
}

static inline void Construct(Alloc a) {}

extern "C" void func_020c8d38(Vec *v, u32 n, const T *x) {
    Buf b;
    T *p;
    T *first;
    T *last;
    u32 i;
    u32 c;

    b.data  = 0;
    b.size  = 0;
    b.cap   = 0;
    b.alloc = &v->cap;
    b.start = 0;
    c       = Recommend(v, v->size + n - v->cap);
    Allocate(&b, c, Alloc());
    b.start = v->size;
    Construct(Alloc());
    p = b.data + b.start + b.size;
    for (i = n; i != 0; i--) {
        *p = *x;
        p++;
    }
    b.size += n;
    first = v->data;
    last  = v->data + v->size;
    Construct(Alloc());
    p = b.data + b.start;
    while (last > first) {
        --last;
        --p;
        new(p) T(*last);
        b.start--;
        b.size++;
    }
    Construct(Alloc());
    v->size = 0;
    {
        u32 *pc = &b.cap;
        u32 t   = v->cap;
        v->cap  = *pc;
        *pc     = t;
    }
    {
        T *t    = v->data;
        v->data = b.data;
        b.data  = t;
    }
    {
        u32 t   = v->size;
        v->size = b.size;
        b.size  = t;
    }
    func_020c90ac(&b);
}
