/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 score;
    u8 flags;
    u8 rank;
    u8 pad[0x25];
} Pl;

typedef struct {
    u8 pad0[0x15a];
    Pl pl[3];
    u8 pad1d2[0x1ea - 0x1d2];
    u8 mode;
    u8 pad1eb[0x1f2 - 0x1eb];
    s16 val;
    u8 bits[3];
} Obj;

typedef struct {
    void *p;
    u16 h[3];
    u8 b;
    u8 mul;
} Ent;

u16 func_020c43cc(void);
extern u8 data_ov010_02152a00;
extern u8 data_ov010_02152a04;
extern Ent data_ov010_02152830[];

void func_ov010_0214a94c(Obj *o) {
    s32 best;
    s32 bestScore;
    s32 i;
    s32 avg[3];
    Ent *e;
    s32 score;
    s32 k;
    s32 rank;
    s32 nGt;
    s32 idx;
    u8 cnt[3];
    s32 j;
    s32 sum;
    s32 n;
    s32 gt;

    idx       = 0;
    bestScore = 0;
    nGt       = 0;
    best      = 3;
    for (i = 0; i < 3; i++) {
        cnt[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        score = o->pl[i].score;
        gt    = 0;
        rank  = 0;
        if (score < bestScore) {
            rank += nGt;
        }
        for (j = i + 1; j < 3; j++) {
            if (score < o->pl[j].score) {
                rank++;
            } else if (score > o->pl[j].score) {
                gt = 1;
            }
        }
        if (gt) {
            nGt++;
        }
        if (rank < best) {
            bestScore = score;
            best      = rank;
        }
        if (data_ov010_02152a00 != 0 && !(o->pl[i].flags & 1)) {
            switch (rank) {
                case 0:
                    o->bits[0] |= 1 << i;
                    break;
                case 1:
                    o->bits[1] |= 1 << i;
                    break;
                case 2:
                    o->bits[2] |= 1 << i;
                    break;
            }
        }
        cnt[rank]++;
        o->pl[i].rank = rank;
    }
    e = &data_ov010_02152830[data_ov010_02152a04];
    for (k = 0; k < 3; k++) {
        n   = cnt[k];
        sum = 0;
        for (j = 0; j < n; j++) {
            if (o->mode & 8) {
                sum += e->b;
            } else {
                sum += e->h[idx++];
            }
        }
        avg[k] = sum / n;
    }
    for (k = 0; k < 3; k++) {
        if ((data_ov010_02152a00 != 0 && k == func_020c43cc()) || (data_ov010_02152a00 == 0 && k == 0)) {
            if (!(o->mode & 1)) {
                o->val = avg[o->pl[k].rank];
                o->val += o->pl[k].score * data_ov010_02152830[data_ov010_02152a04].mul;
            }
        }
    }
}
