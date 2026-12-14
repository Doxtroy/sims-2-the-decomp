/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    void *vt;
    s32 id;
} Node;

typedef struct {
    u32 flags;
    s32 a[2];
    u8 o0c[0xc];
    u8 o18[0x2164 - 0x18];
    s32 f2164;
    s32 f2168;
    s32 f216c;
    s32 f2170;
    u8 pad2174[0x21b0 - 0x2174];
    s32 f21b0;
    s32 f21b4;
    u8 pad21b8[0x21d0 - 0x21b8];
    s32 f21d0;
    u8 pad21d4[4];
    u8 f21d8;
    u8 f21d9;
    u8 pad21da[2];
    u8 o21dc[0x2f60 - 0x21dc];
    s32 f2f60;
    s32 f2f64;
    s32 f2f68;
    u8 f2f6c;
    u8 pad2f6d[3];
    s32 f2f70;
    s32 f2f74;
    u8 o2f78[0x2fa4 - 0x2f78];
    u8 o2fa4[0x3030 - 0x2fa4];
    u8 o3030[0x41dc - 0x3030];
    s32 f41dc;
    u8 pad41e0[4];
    s32 f41e4;
    s32 f41e8;
    u16 f41ec;
    u16 f41ee;
    u8 pad41f0[0x4408 - 0x41f0];
    s32 f4408[2];
    s32 f4410[2];
    s32 f4418[33];
    u8 pad449c[0x44c4 - 0x449c];
    s32 f44c4;
    u8 pad44c8[4];
    s32 f44cc;
    u8 pad44d0[4];
    s32 f44d4;
    u8 pad44d8[0x4530 - 0x44d8];
    u8 o4530[0x4620 - 0x4530];
    u8 o4620[0x4648 - 0x4620];
    u8 o4648[0x4670 - 0x4648];
    Node *n[3];
    u8 pad467c[0x479c - 0x467c];
    s32 f479c;
    u8 pad47a0[0x47ac - 0x47a0];
    u8 o47ac[0x47c4 - 0x47ac];
    s32 f47c4;
    u8 pad47c8[0x47d0 - 0x47c8];
    u16 f47d0;
    u8 pad47d2[2];
    u8 o47d4[0x47f0 - 0x47d4];
    u8 o47f0[0x480c - 0x47f0];
    s32 f480c;
    s32 f4810;
    s32 f4814[3];
} Game;

extern s32 data_0211fb08;
extern s32 data_0213e6f4;
extern Game *data_0213e434;
extern u8 data_02131f60[];
extern u8 data_02131fdc[];
extern u8 data_02131ffc[];
extern u8 data_02131fec[];

void *func_0205ede8(void *);
void *func_02083efc(void *);
void func_02074bec(void *);
void *func_020825b0(void *);
void func_02077a94(void *);
void func_02082f5c(void *);
void func_0205e868(void *);
void func_0205f3e8(void *);
void func_0206403c(void *);
void func_0208af74(void *);
void func_0204d268(void *);
void func_02046384(void *, s32, s32);
void func_0200dfd0(s32, void *);
void *func_0204688c(s32, s32, s32);

Game *func_02065ae0(Game *g) {
    s32 i;
    s32 t;
    s32 *p;
    Node *n;

    g->flags = 0;
    for (i = 0; i < 2; i++) {
        g->a[i] = 0;
    }
    func_0205ede8(g->o0c);
    func_02083efc(g->o18);
    t        = data_0211fb08 << 12;
    g->f2164 = t;
    g->f2168 = t;
    g->f216c = 0;
    g->f2170 = 0;
    g->f21b0 = 0;
    g->f21b4 = -1;
    g->f21d0 = -1;
    g->f21d8 = 0;
    g->f21d9 = 0;
    func_02074bec(&g->f2164);
    func_020825b0(g->o21dc);
    g->f2f60 = 0;
    g->f2f64 = 0;
    g->f2f68 = 0;
    g->f2f6c = 0;
    g->f2f70 = 0;
    g->f2f74 = 0;
    func_02077a94(g->o2f78);
    func_02082f5c(g->o2fa4);
    func_0205e868(g->o3030);
    g->f41dc = data_0213e6f4;
    g->f41e4 = 0x80000000;
    g->f41e8 = 0x80000000;
    g->f41ec = 0;
    g->f41ee = 0;
    for (i = 0; i < 2; i++) {
        g->f4408[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        g->f4410[i] = 0;
    }
    p = g->f4418;
    do {
        *p = 0x80000000;
    } while (++p != &g->f4418[33]);
    g->f44c4 = 0x80000000;
    g->f44cc = 0x80000000;
    g->f44d4 = 0x80000000;
    func_0205f3e8(g->o4530);
    func_0206403c(g->o4620);
    func_0208af74(g->o4648);
    g->f479c = 0;
    g->f47c4 = 0x80000000;
    func_0204d268(g->o47d4);
    func_0204d268(g->o47f0);
    g->f480c = 0x80000000;
    g->f4810 = 0x80000000;
    for (i = 0; i < 3; i++) {
        g->f4814[i] = 0;
    }
    data_0213e434 = g;
    func_02046384(g->o47ac, 0, 0x28);
    g->f47d0 = 0x39;
    func_0200dfd0(0x39, g->o47ac);
    g->flags |= 1;
    n = func_0204688c(8, 3, 4);
    if (n != NULL) {
        n->vt = data_02131f60;
        n->id = 0;
        n->vt = data_02131fdc;
    }
    g->n[0] = n;
    n       = func_0204688c(8, 3, 4);
    if (n != NULL) {
        n->vt = data_02131f60;
        n->id = 1;
        n->vt = data_02131ffc;
    }
    g->n[1] = n;
    n       = func_0204688c(8, 3, 4);
    if (n != NULL) {
        n->vt = data_02131f60;
        n->id = 2;
        n->vt = data_02131fec;
    }
    g->n[2]  = n;
    g->f4810 = 0x80000000;
    return g;
}
