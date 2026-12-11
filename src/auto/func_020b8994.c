/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"
typedef struct {
    u8 val;
    u8 n;
    u8 pad;
    u8 keys[17];
} Sub;
typedef struct {
    u8 pad0[4];
    Sub *subs;
    u8 pad8;
    u8 count;
    u8 a;
    u8 b;
    u8 c;
} Info;
typedef struct {
    u8 pad[0x2c];
    Info *info;
} X;
typedef struct {
    u8 pad[0xc];
    u32 bits;
} Y;
typedef struct {
    u8 pad0[4];
    X *x;
    u32 flags;
    u8 pad[0xa0];
    u8 id;
    u8 pad2[3];
    Y *y;
} Obj;

static inline int Find(Sub *s, u8 key, u32 *v) {
    int j;
    for (j = 0; j < s->n; j++) {
        if (key == s->keys[j]) {
            *v = s->val;
            return 1;
        }
    }
    return 0;
}

static inline int Lookup(Info *info, int id, u32 *v) {
    int i;
    for (i = 0; i < info->count; i++) {
        if (Find(&info->subs[i], id, v)) {
            if (info->a == id || info->b == id) {
                if (info->c) {
                    if (*v > 13) {
                        *v = 13;
                    }
                } else {
                    if (*v > 0) {
                        *v = 0;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

void func_020b8994(Obj *o) {
    Info *info = o->x->info;
    int id;
    u32 v = 0x1f;
    if (o->flags & 4) {
        id = o->id;
    } else {
        id = -1;
    }
    if (Lookup(info, id, &v)) {
        o->y->bits = (o->y->bits & ~0x1f0000) | (v << 16);
    }
}
