/* compiler: 1.2/sp2p3 -pragma "opt_dead_assignments off" */
#include "m2c.h"

typedef struct T {
    u32 a;
    u32 b;
} T;

typedef struct S {
    T *ptr;
    T *ptr2;
    T buf[0x260];
    u8 used[0x20];
    u8 count;
    u8 count2;
    u8 flag;
    u8 pad;
} S;

void func_0204625c(s32, void *, s32, s32, s32);
extern s32 data_027e0000;
extern S data_0213af10[];
extern const T data_0211e714;

static inline void SetEntry(u32 idx, u32 *v) {
    u8 *base;

    base                = (u8 *) data_0213af10[data_027e0000].ptr + idx * 8;
    *(u32 *) (base)     = v[0];
    *(u32 *) (base + 4) = v[1];
    base                = (u8 *) data_0213af10[data_027e0000].ptr + 0x400 + idx * 8;
    *(u32 *) (base)     = v[0];
    *(u32 *) (base + 4) = v[1];
}

void func_0204953c(void) {
    T t;
    u32 i;
    u32 j;
    s32 off;
    u8 *c2;
    u8 *c1;
    u8 *fl;

    *(s32 *) &data_027e0000          = 1;
    data_0213af10[data_027e0000].ptr = data_0213af10[data_027e0000].buf;
    t                                = data_0211e714;
    for (i = 0; i < 0x80; i++) {
        SetEntry(i, (u32 *) &t);
    }
    func_0204625c(3, data_0213af10[data_027e0000].ptr, data_027e0000 * 0x400 + 0x7000000, 0x400, 0x20);
    c2            = &data_0213af10[0].count2;
    c1            = &data_0213af10[0].count;
    off           = data_027e0000 * sizeof(S);
    c2[(s32) off] = 0;
    c1[(s32) off] = 0;
    for (j = 0; j < 0x20; j++) {
        ((S *) ((u8 *) data_0213af10 + (s32) off))->used[j] = 0;
    }
    data_0213af10[data_027e0000].ptr2                                      = data_0213af10[data_027e0000].buf + 0x100;
    fl                                                                     = &data_0213af10[0].flag;
    fl[data_027e0000 * sizeof(S)]                                          = 0;
    *(s32 *) &data_027e0000                                                = 0;
    ((S *) ((s32) data_0213af10 + (s32) (data_027e0000 * sizeof(S))))->ptr = data_0213af10[data_027e0000].buf;
    for (i = 0; i < 0x80; i++) {
        SetEntry(i, (u32 *) &t);
    }
    func_0204625c(3, data_0213af10[data_027e0000].ptr, data_027e0000 * 0x400 + 0x7000000, 0x400, 0x20);
    off           = data_027e0000 * sizeof(S);
    c2[(s32) off] = 0;
    c1[(s32) off] = 0;
    for (j = 0; j < 0x20; j++) {
        ((S *) ((u8 *) data_0213af10 + (s32) off))->used[j] = 0;
    }
    data_0213af10[data_027e0000].ptr2 = data_0213af10[data_027e0000].buf + 0x100;
    fl[data_027e0000 * sizeof(S)]     = 0;
}
