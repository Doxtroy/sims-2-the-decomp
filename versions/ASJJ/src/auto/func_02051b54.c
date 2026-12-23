/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 cnt;
    void *p4;
    u8 b8;
    u8 pad9;
    u16 a;
    u16 c;
    u8 e;
    u8 padf;
    void *p10;
    void *p14;
    void *p18;
    void *p1c;
} Sub;

typedef struct {
    Sub s[2];
} Ent;

typedef struct {
    s32 cur;
    u8 pad4[4];
    Sub *a;
    Sub *b;
    s32 x;
    s32 z;
    s32 y;
    s32 n;
    u8 pad20[0x10];
    s32 mode;
    u8 pad34[0x10];
} G;

typedef struct {
    u16 id, b, c, d;
} FontId;

extern G data_0213d698[2];
extern Ent data_0213d8a8[9];
extern s32 data_027e0000;
void func_0204450c(u16);
void func_02051e7c(s32, s32);

/* Selects font set idx (loads it when it is not the current one) and the colour / position of the text. */
void func_02051b54(s32 idx, s32 a, s32 b) {
    G *g;
    s32 cur;
    Ent *e;
    Sub *f;
    Sub *f2;

    g = data_0213d698;
    g += data_027e0000;
    cur = g->cur;
    if (idx != cur) {
        if (cur != 9) {
            f = &data_0213d8a8[cur].s[0];
            if (f->cnt != 0) {
                f->cnt--;
                func_0204450c(f->id);
                if (f->cnt == 0) {
                    f->a   = 0;
                    f->c   = 0;
                    f->b8  = 0;
                    f->e   = 0;
                    f->p10 = 0;
                    f->p18 = 0;
                    f->p14 = 0;
                    f->p1c = 0;
                    f->p4  = 0;
                }
            }
            cur = data_0213d698[data_027e0000].cur;
            cur *= 0x40; /* sizeof(Ent) */
            e  = (Ent *) (cur + (s32) data_0213d8a8);
            f2 = &e->s[1];
            if (f2->cnt != 0) {
                f2->cnt--;
                func_0204450c(f2->id);
                if (f2->cnt == 0) {
                    f2->a   = 0;
                    f2->c   = 0;
                    f2->b8  = 0;
                    f2->e   = 0;
                    f2->p10 = 0;
                    f2->p18 = 0;
                    f2->p14 = 0;
                    f2->p1c = 0;
                    f2->p4  = 0;
                }
            }
        }
        data_0213d698[data_027e0000].cur = idx;
        func_02051e7c(idx, 0);
        func_02051e7c(idx, 1);
    }
    data_0213d698[data_027e0000].a = &data_0213d8a8[idx].s[0];
    data_0213d698[data_027e0000].b = &data_0213d8a8[idx].s[1];
    data_0213d698[data_027e0000].n = data_0213d698[data_027e0000].b->e;
    if (data_0213d698[data_027e0000].mode == 1) {
        data_0213d698[data_027e0000].x = a;
        data_0213d698[data_027e0000].y = 0;
    } else {
        data_0213d698[data_027e0000].x = a & 0xf;
        data_0213d698[data_027e0000].y = (a >> 4) << 12;
    }
    data_0213d698[data_027e0000].z = b;
}
