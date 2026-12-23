/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 pos[4];
    s32 state;
    u8 pad14[0x24 - 0x14];
    s32 thing;
    s32 f28;
} Slot;

typedef struct {
    s32 kind;
    u8 slot;
    u8 pad5[3];
} Ent;

typedef struct {
    u8 p0[0x2c];
    s32 id;
    u16 target;
    u16 f32;
    u8 f34;
    u8 active;
    u8 f36;
    u8 p37[5];
    u16 arg;
    u8 p3e[0x4c - 0x3e];
} Act;

typedef struct {
    Slot slots[57];
    u8 pad[0x9e4 - 57 * 0x2c];
    Ent e[5];
    Act act[10];
    u8 fd04;
    u8 fd05;
    u16 fd06;
    u8 fd08;
} W;

typedef struct {
    u8 id;
    u8 pad[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} House;

typedef struct {
    u8 pad0[0x3038];
    u8 f3030[0x4200 - 0x3038];
    House houses[6];
} G;

typedef struct {
    u8 p0[0xf4];
    s32 cur;
} Mgr;

typedef struct {
    u8 p0[0xda8];
    s32 fda8;
} T;

extern G *data_0213df5c;
extern Mgr *data_0213e0a8;
extern T *data_02139a84;

s32 func_02073f74(s32);
void func_0205f508(u32, s32);
void func_0205e4b0(void *p, s32 a, s32 b, s32 c, void *d, s32 e);
void func_02001944(s32);
void func_02071e34(s32, s32, s32);
void func_02001914(void);

static inline void Zero4(s32 *p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

static inline s32 Cur(void) {
    return data_0213e0a8->cur;
}

static inline s32 Has(W *w, s32 id) {
    u8 i;
    for (i = 0; i < 10; i++) {
        if (w->act[i].active != 0 && w->act[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static inline Act *Find(W *w, s32 id) {
    u8 i;
    for (i = 0; i < 10; i++) {
        if (w->act[i].active != 0 && w->act[i].id == id) {
            return &w->act[i];
        }
    }
    return 0;
}

void func_0207b56c(W *w) {
    u8 i;

    if (!Has(w, 0xa19)) {
        for (i = 0; i < 5; i++) {
            if (w->e[i].slot != 0x3f && w->slots[w->e[i].slot].state == 5 && w->e[i].kind != Cur() &&
                w->slots[w->e[i].slot].thing == 0) {
                s32 c80;
                s32 cd1;
                s32 c53;
                s32 c6a;
                s32 cb9;
                s32 ce9;
                s32 text;
                s32 item;
                s32 found;
                s32 n;
                G *g;
                s32 j;
                n   = func_02073f74(w->e[i].kind);
                g   = data_0213df5c;
                c80 = 0;
                cd1 = 0;
                c53 = 0;
                c6a = 0;
                cb9 = 0;
                ce9 = 0;
                for (j = 0; j < *(s32 *) ((u8 *) g + n * 0x58 + 0x4254); j++) {
                    u8 id = g->houses[n].items[j].id;
                    if (id >= 0x80 && id <= 0x8f) {
                        c80 = 1;
                    } else if (id >= 0x6a && id <= 0x7f) {
                        c6a = 1;
                    } else if (id >= 0xd1 && id <= 0xe8) {
                        cd1 = 1;
                    } else if (id >= 0xb9 && id <= 0xd0) {
                        cb9 = 1;
                    } else if (id >= 0xe9 && id <= 0xf4) {
                        ce9 = 1;
                    } else if (id >= 0x53 && id <= 0x5b) {
                        c53 = 1;
                    }
                }
                found = 0;
                item  = 0x3f;
                text  = 0;
                if (c80 == 0) {
                    found = 1;
                    item  = 0x80;
                    text  = 0xa12;
                } else if (c6a == 0) {
                    item  = 0x6a;
                    text  = 0xa14;
                    found = 1;
                }
                if (cd1 == 0) {
                    found = 1;
                    item  = 0xd1;
                    text  = 0xa17;
                } else if (cb9 == 0) {
                    item  = 0xb9;
                    text  = 0xa15;
                    found = 1;
                }
                if (ce9 == 0) {
                    found = 1;
                    item  = 0xe9;
                    text  = 0xa16;
                } else if (c53 == 0) {
                    item  = 0x53;
                    text  = 0xa13;
                    found = 1;
                }
                if (found) {
                    s32 b[4];
                    Zero4(b);
                    func_0205f508(w->e[i].slot, item);
                    func_0205e4b0(data_0213df5c->f3030, w->e[i].slot, text, 0x126, b, 0);
                    w->fd08 = 1;
                    return;
                }
            }
        }
    } else {
        s32 j;
        u8 k;
        s32 n;
        G *g;
        s32 t;
        Act *a;
        a = Find(w, 0xa19);
        for (k = 0; k < 5; k++) {
            if (a->target == w->e[k].slot) {
                n = func_02073f74(w->e[k].kind);
                g = data_0213df5c;
                for (j = 0; j < *(s32 *) ((u8 *) g + n * 0x58 + 0x4254); j++) {
                    s32 same = 0;
                    if (g->houses[n].items[j].id >= 0x80 && g->houses[n].items[j].id <= 0x8f && a->arg >= 0x80 &&
                        a->arg <= 0x8f) {
                        same = 1;
                    } else if (g->houses[n].items[j].id >= 0x6a && g->houses[n].items[j].id <= 0x7f && a->arg >= 0x6a &&
                               a->arg <= 0x7f) {
                        same = 1;
                    } else if (g->houses[n].items[j].id >= 0xd1 && g->houses[n].items[j].id <= 0xe8 && a->arg >= 0xd1 &&
                               a->arg <= 0xe8) {
                        same = 1;
                    } else if (g->houses[n].items[j].id >= 0xb9 && g->houses[n].items[j].id <= 0xd0 && a->arg >= 0xb9 &&
                               a->arg <= 0xd0) {
                        same = 1;
                    } else if (g->houses[n].items[j].id >= 0xe9 && g->houses[n].items[j].id <= 0xf4 && a->arg >= 0xe9 &&
                               a->arg <= 0xf4) {
                        same = 1;
                    } else if (g->houses[n].items[j].id >= 0x53 && g->houses[n].items[j].id <= 0x5b && a->arg >= 0x53 &&
                               a->arg <= 0x5b) {
                        same = 1;
                    }
                    if (same) {
                        a->active = 0;
                        w->fd08   = 1;
                        t         = data_02139a84->fda8;
                        func_02001944(0);
                        func_02071e34(t + 0x24, 0x972, 0x973);
                        func_02001914();
                        return;
                    }
                }
            }
        }
    }
}
