/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *data;
    u8 kind;
} Ent8;
typedef struct {
    u8 *data;
    u8 *str;
    u8 kind;
} Ent12;
typedef struct {
    void *list;
    u16 a;
    u16 cnt;
} Grp;
typedef struct {
    u8 pad0[0xC];
    u8 *top;
} Heap;
typedef struct {
    u8 pad0[2];
    u8 n2;
    u8 n3;
    u8 n4;
    u8 n5;
    u8 n6;
    u8 pad7;
    u16 off8;
    u16 offA;
    u16 offC;
    u16 offE;
    u8 body[1];
} Src;
typedef struct {
    u16 size;
    u8 off;
    u8 kind;
} Rec;
typedef struct {
    Heap *heap;
    Grp *grps;
    void *f8;
    Ent8 *entsC;
    Ent8 *ents10;
    Ent12 *ents14;
    u16 cnt18;
    u16 cnt1A;
    u16 cnt1C;
    u16 cnt1E;
    u16 cnt20;
} Obj;

extern void *func_02111fd4(void *, s32, s32, s32, void *, void *);
extern void func_02052384(Grp *, Heap *, u32, u8 *);
extern void func_020526a8(Obj *, Heap *, Src *);
extern void func_02052494(void);
extern void func_02052490(void);
extern void func_0205232c(void);
extern void func_02052328(void);
extern void func_02052340(void);
extern void func_0205233c(void);
extern void func_020522fc(void);
extern void func_020522f8(void);

void func_02052848(Obj *o, Heap *h, Src *s) {
    o->heap  = h;
    o->cnt18 = s->n2;
    o->cnt1A = s->n3;
    o->cnt1E = s->n6;
    o->cnt1C = s->n4;
    o->cnt20 = s->n5;
    if (o->cnt18 != 0) {
        u8 *p;
        u16 i;
        o->grps = (Grp *) func_02111fd4(h->top, o->cnt18, 8, 8, (void *) func_02052494, (void *) func_02052490);
        h->top += o->cnt18 * 8 + 8;
        p = s->body;
        for (i = 0; i < o->cnt18; i++) {
            func_02052384(&o->grps[i], h, i, p);
            p += *(u16 *) p;
        }
    }
    func_020526a8(o, h, s);
    if (o->cnt1E != 0) {
        u16 *t;
        u8 *k;
        u16 i;
        o->ents10 = (Ent8 *) func_02111fd4(h->top, o->cnt1E, 8, 8, (void *) func_0205232c, (void *) func_02052328);
        h->top += o->cnt1E * 8 + 8;
        t = (u16 *) (s->body + s->offE);
        k = (u8 *) (t + o->cnt1E);
        for (i = 0; i < o->cnt1E; i++) {
            u8 *d   = (u8 *) t + t[i];
            Ent8 *e = &o->ents10[i];
            e->kind = k[i];
            e->data = d;
        }
    }
    if (o->cnt1C != 0) {
        u16 *t;
        u8 *k;
        u16 i;
        o->entsC = (Ent8 *) func_02111fd4(h->top, o->cnt1C, 8, 8, (void *) func_02052340, (void *) func_0205233c);
        h->top += o->cnt1C * 8 + 8;
        t = (u16 *) (s->body + s->offA);
        k = (u8 *) (t + o->cnt1C);
        for (i = 0; i < o->cnt1C; i++) {
            u8 *d   = (u8 *) t + t[i];
            Ent8 *e = &o->entsC[i];
            e->kind = k[i];
            e->data = d;
        }
    }
    if (o->cnt20 != 0) {
        u8 *p;
        u16 i;
        o->ents14 = (Ent12 *) func_02111fd4(h->top, o->cnt20, 12, 8, (void *) func_020522fc, (void *) func_020522f8);
        h->top += o->cnt20 * 12 + 8;
        p = s->body + s->offC;
        for (i = 0; i < o->cnt20; i++) {
            u8 *d    = p + p[2];
            Ent12 *e = &o->ents14[i];
            e->kind  = p[3];
            e->data  = p;
            e->str   = d;
            p += *(u16 *) p;
        }
    }
}
