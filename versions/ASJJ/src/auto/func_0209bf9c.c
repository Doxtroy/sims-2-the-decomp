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

extern Game *data_0213e0c0;
extern Rect data_02124364[];
extern Rect data_02124394[];
extern u8 data_02124328[];
extern u8 data_02124334[];

s32 func_0204ca7c(s32);
void func_020d516c(s32, void *);

static inline s32 Overlap(Rect a, Rect b) {
    if (a.r.x1 <= b.r.x0 || a.r.y1 <= b.r.y0 || a.r.x0 >= b.r.x1 || a.r.y0 >= b.r.y1) {
        return 0;
    }
    return 1;
}

void func_0209bf9c(void) {
    s32 i;
    s32 off;
    Ent *p;
    Ent *e;
    Rect a;
    Rect b;
    Rect c;
    Rect d;
    u32 word;

    p = &data_0213e0c0->player;
    if (p->type == 4) {
        return;
    }
    if (p->y < 6) {
        p->type = 4;
        return;
    }
    p->y -= 6;
    for (i = 0, off = 0; i < 29; i++, off += 4) {
        e = (Ent *) ((u8 *) data_0213e0c0 + (u32) off);
        if (e->type < 5) {
            a.r.x0 = p->x + data_02124364[p->type].r.x0;
            a.r.y0 = p->y + data_02124364[p->type].r.y0;
            a.r.x1 = p->x + data_02124364[p->type].r.x1;
            a.r.y1 = p->y + data_02124364[p->type].r.y1;
            word   = a.w;
            b.r.x0 = e->x + data_02124394[e->type].r.x0;
            b.r.y0 = e->y + data_02124394[e->type].r.y0;
            b.r.x1 = e->x + data_02124394[e->type].r.x1;
            b.r.y1 = e->y + data_02124394[e->type].r.y1;
            c.w    = word;
            d.w    = b.w;
            if (Overlap(c, d)) {
                if (e->type == 4) {
                    data_0213e0c0->score += data_02124328[func_0204ca7c(3)];
                } else {
                    data_0213e0c0->score += data_02124334[e->type];
                    data_0213e0c0->left--;
                }
                func_020d516c(0x2c, data_0213e0c0->sound + 0x78);
                p->type  = 4;
                e->type  = 6;
                e->state = 8;
                return;
            }
        }
    }
}
