/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

typedef struct {
    s32 id;
    u8 pad4[6];
    u8 f15a;
    u8 f15b;
    u8 f15c;
    u8 padd[0x1b];
} Ent;

typedef struct {
    u8 pad0[0x150];
    Ent ent[3];
    s32 f1c8;
    s32 f1cc;
    s32 f1d0;
    s32 f1d4;
    s32 f1d8;
    s32 f1dc;
    s32 f1e0;
    u8 pad1e4[6];
    u8 f1ea;
    u8 pad1eb[0xc];
    char names[3][0x10];
} Obj;

void func_0205095c(u8);
void func_020509e8(char *);
void func_02050a80(char *);
s32 func_02051578(s32, s32, s32 *, s32, char *, s32);
void func_02051b30(s32);
void func_02051b54(s32, s32, s32);
void func_02051dbc(S16);
char *func_020524a8(s32);
void func_02083e80(s32 *, s32 *, s32, s32);
void func_02083ea4(s32 *, s32 *, s32 *, char *, s32, s32);
void func_02083fb4(s32, s32, s32, s32);
extern char *data_0213df5c;
extern S16 data_ov010_02152634;
extern u8 data_ov010_02152a00;

void func_ov010_0214a600(Obj *o) {
    s32 n;
    s32 i;
    u8 order[3];
    s32 sc;
    s32 res;
    char *s;
    u8 idx;

    n   = 0;
    sc  = 0;
    res = 0x3e;
    for (i = 0; i < 3; i++) {
        order[i] = 3;
    }
    for (i = 0; i < 3; i++) {
        if (o->ent[i].f15c == 0) {
            order[n++] = i;
        }
    }
    for (i = 0; i < 3; i++) {
        if (o->ent[i].f15c == 1) {
            order[n++] = i;
        }
    }
    for (i = 0; i < 3; i++) {
        if (o->ent[i].f15c == 2) {
            order[n++] = i;
        }
    }
    func_02051dbc(data_ov010_02152634);
    func_02051b54(3, 0, -1);
    func_02051b30(0xC);
    o->f1d0 = 0;
    o->f1d4 = 0;
    for (i = 0; i < 3; i++) {
        idx = order[i];
        if (!(o->ent[idx].f15b & 1)) {
            if (o->f1ea & 1) {
                s = func_020524a8(o->ent[idx].id);
            } else if (data_ov010_02152a00 != 0) {
                s = o->names[idx];
            } else {
                s = data_0213df5c + 0x53;
            }
        } else {
            s = func_020524a8(o->ent[idx].id);
        }
        func_02050a80(s);
        func_0205095c(o->ent[order[i]].f15a);
        func_020509e8(func_020524a8(order[i] + 0x6d6));
        func_02083ea4(&o->f1d0, &o->f1d4, &sc, func_020524a8(o->ent[order[i]].f15c + 0x6d9), 0, 0);
        func_02083e80(&o->f1c8, &o->f1cc, o->f1d0, o->f1d4);
        o->f1d8 = o->f1c8 * 8 + o->f1d0 * 8 / 2;
        o->f1dc = (o->f1d0 - 2) * 8;
        o->f1e0 = (o->f1cc + 1) * 8 + 3;
    }
    func_02083fb4(o->f1c8, o->f1cc, o->f1d0, o->f1d4);
    for (i = 0; i < 3; i++) {
        idx = order[i];
        if (!(o->ent[idx].f15b & 1)) {
            if (o->f1ea & 1) {
                s = func_020524a8(o->ent[idx].id);
            } else if (data_ov010_02152a00 != 0) {
                s = o->names[idx];
            } else {
                s = data_0213df5c + 0x53;
            }
        } else {
            s = func_020524a8(o->ent[idx].id);
        }
        func_02050a80(s);
        func_0205095c(o->ent[order[i]].f15a);
        func_020509e8(func_020524a8(order[i] + 0x6d6));
        res = func_02051578(res, o->f1d8, &o->f1e0, o->f1dc, func_020524a8(o->ent[order[i]].f15c + 0x6d9), 1);
    }
}
