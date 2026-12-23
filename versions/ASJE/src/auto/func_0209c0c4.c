/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" -pragma "opt_loop_invariants off" -pragma "opt_dead_assignments off" */
#include "m2c.h"

/* byte rectangle, copied as one word */
typedef union {
    struct {
        u8 x0, y0, x1, y1;
    } r;
    u32 w;
} Rect;

typedef struct {
    u8 x, y, type, state;
} Ent;

typedef struct {
    Ent ents[29];
    u8 pad74[0xa4 - 0x74];
    Ent player;
    u8 *sound;
    u8 padAC[0xbc - 0xac];
    s32 score;
    u8 padC0[3];
    u8 left;
} Game;

extern Game *data_0213e458;
extern Rect data_021246fc[];
extern Rect data_0212472c[];
extern u8 data_021246c0[];
extern u8 data_021246cc[];

s32 func_0204c9f8(s32);
void func_020d5544(s32, void *);

static inline s32 Overlap(Rect a, Rect b) {
    if (a.r.x1 <= b.r.x0 || a.r.y1 <= b.r.y0 || a.r.x0 >= b.r.x1 || a.r.y0 >= b.r.y1) {
        return 0;
    }
    return 1;
}

void func_0209c0c4(void) {
    s32 i;
    s32 off;
    Ent *p;
    Ent *e;
    Rect a;
    Rect b;
    Rect c;
    Rect d;
    u32 word;

    p = &data_0213e458->player;
    if (p->type == 4) {
        return;
    }
    if (p->y < 6) {
        p->type = 4;
        return;
    }
    p->y -= 6;
    for (i = 0, off = 0; i < 29; i++, off += 4) {
        e = (Ent *) ((u8 *) data_0213e458 + (u32) off);
        if (e->type < 5) {
            a.r.x0 = p->x + data_021246fc[p->type].r.x0;
            a.r.y0 = p->y + data_021246fc[p->type].r.y0;
            a.r.x1 = p->x + data_021246fc[p->type].r.x1;
            a.r.y1 = p->y + data_021246fc[p->type].r.y1;
            word   = a.w;
            b.r.x0 = e->x + data_0212472c[e->type].r.x0;
            b.r.y0 = e->y + data_0212472c[e->type].r.y0;
            b.r.x1 = e->x + data_0212472c[e->type].r.x1;
            b.r.y1 = e->y + data_0212472c[e->type].r.y1;
            c.w    = word;
            d.w    = b.w;
            if (Overlap(c, d)) {
                if (e->type == 4) {
                    data_0213e458->score += data_021246c0[func_0204c9f8(3)];
                } else {
                    data_0213e458->score += data_021246cc[e->type];
                    data_0213e458->left--;
                }
                func_020d5544(0x2c, data_0213e458->sound + 0x78);
                p->type  = 4;
                e->type  = 6;
                e->state = 8;
                return;
            }
        }
    }
}
