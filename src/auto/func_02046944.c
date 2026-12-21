/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry {
    u8 name[8];
    s16 x;
    s16 y;
    u8 fc;
    u8 fd;
} Entry;

typedef struct Mgr {
    u8 **objs;
    u16 unk_04;
    u16 count;
} Mgr;

void *func_0204688c(s32 size, s32 a, s32 b);
void *func_020170c4(void *p, s32 n);
void func_02049b00(void *p, s32 v);
void func_02016708(void *p, Entry *e);
void func_020165bc(void *p, s32 v);

void func_02046944(Mgr *o, Entry *e, u32 n) {
    volatile s32 fr[4];
    s32 v;
    u32 i;
    s32 base;
    void *p;
    Entry *ent;

    ent  = e;
    base = o->count;
    for (i = 0; i < n; i++) {
        p = func_0204688c(0x74, 0, 4);
        if (p != NULL) {
            p = func_020170c4(p, o->count);
        }
        o->objs[base + i] = p;
        func_02049b00(o->objs[base + i], ent->fd);
        func_02016708(o->objs[base + i], e + i);
        func_020165bc(o->objs[base + i], ent->fc);
        v                                   = ent->x << 12;
        fr[0]                               = v;
        fr[2]                               = v;
        *(s32 *) (o->objs[base + i] + 0x50) = v;
        v                                   = ent->y << 12;
        fr[1]                               = v;
        fr[3]                               = v;
        *(s32 *) (o->objs[base + i] + 0x54) = v;
        o->count++;
        ent++;
    }
}
