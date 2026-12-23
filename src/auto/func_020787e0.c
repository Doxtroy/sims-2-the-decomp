/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 slot[0x54];
    s32 count;
} Grp;

typedef struct {
    s32 kind;
    u8 id;
    u8 unk_05[3];
} Slot;

typedef struct {
    s32 unk_00[4];
    s32 state;
    u8 unk_14[4];
    u16 unk_18;
    u8 unk_1a[0x12];
} Ent;

typedef struct {
    Ent ent[0x39];
    u8 unk_9cc[0x9e4 - 0x9cc];
    Slot slots[5];
    u8 unk_a0c[0xd08 - 0xa0c];
    u8 unk_d08;
} W;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Clock;

typedef struct {
    u8 pad0[0x21dc];
    W w;
    u8 pad1[0x3030 - 0x21dc - sizeof(W)];
    u8 f3030[0x41f8 - 0x3030];
    Grp grps[6];
    u8 pad4408[0x47f0 - 0x4408];
    Clock clock;
} G;

typedef struct {
    u16 *lines;
    u8 unk_04[0x10];
} Tb14;

typedef struct {
    u16 v[67];
} List;

typedef void (*Fn)(s32, u8);

extern G *data_0213e434;
extern List data_0213287c;
extern Fn data_02121678[];
extern Tb14 data_02121944[];

s32 func_0204cbb4(s32, s32);
s32 func_0207c038(W *, s32);
s32 func_020733f0(Grp *);
s32 func_02073f8c(s32);
void func_02073b48(Grp *, s32, s32);
void func_0205e398(void *, s32, s32, s32, void *, void *);

void func_020787e0(W *w, u8 o, s32 id, u8 type) {
    List list;
    s32 a[4];
    u8 b[4];
    s32 kind;
    s32 fn;
    s32 line;
    G *game;
    Clock *c;

    a[0] = 0;
    a[1] = (u16) func_0204cbb4(0x911, 0x918);
    a[2] = func_0207c038(w, o) + 0x143;
    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    if (a[2] == 0x182) {
        a[2] = 0x158;
    }
    kind = id;
    if (id == 0x8ed || id == 0x8ad || id == 0x8cb || id == 0x88f) {
        kind = 0x870;
    } else if (id == 0x8ee || id == 0x8ae || id == 0x8cc || id == 0x890) {
        kind = 0x871;
    } else if (id == 0x8e1 || id == 0x8a1 || id == 0x8bf || id == 0x883) {
        kind = 0x864;
    } else if (id == 0x8ea || id == 0x8aa || id == 0x8c8 || id == 0x88c) {
        kind = 0x86d;
    }
    a[3] = func_020733f0(data_0213e434->grps);
    b[3] = 1;
    if (kind == 0x864) {
        a[2] = func_0204cbb4(0x189, 0x19e) - 0x186;
    } else if (kind == 0x86d || kind == 0x870) {
        u16 n;
        list = data_0213287c;
        n    = 0;
        while (list.v[n] != 0x1a1) {
            n++;
        }
        a[2] = list.v[func_0204cbb4(0, n - 1)] - 0x3b;
    } else if (kind == 0x871) {
        W *g;
        Slot *s;
        u8 i;
        s32 idx;
        s32 r;
        Grp *p;
        g = &data_0213e434->w;
        s = 0;
        for (i = 0; i < 5; i++) {
            if (o == g->slots[i].id) {
                s = &g->slots[i];
                break;
            }
        }
        idx = func_02073f8c(s->kind);
        if (data_0213e434->grps[idx].count > 0) {
            r    = func_0204cbb4(0, data_0213e434->grps[idx].count - 1);
            p    = data_0213e434->grps;
            a[2] = p[idx].slot[r * 4];
            func_02073b48(p, idx, r);
        }
    }
    fn = id - 0x853;
    if (kind == 0x864) {
        data_02121678[fn](o, a[2]);
        a[2] += 0xa48;
    } else if (kind == 0x86d || kind == 0x870 || kind == 0x871) {
        data_02121678[fn](o, a[2]);
        a[2] += 0x1cf;
    } else {
        data_02121678[fn](o, a[2] - 0x143);
    }
    game = data_0213e434;
    c    = &game->clock;
    if (c->unk_04 == 9 && (u16) c->unk_08 == 0x13) {
        line = data_02121944[16].lines[type + 4];
    } else {
        line = data_02121944[w->ent[o].unk_18].lines[type + 4];
    }
    func_0205e398(game->f3030, o, id, line, a, b);
    w->unk_d08 = 1;
}
