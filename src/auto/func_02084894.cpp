/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Thing {
    s32 vt;
    u32 flags;
    u8 pad8[0x14c - 8];
    u8 f14c[0x1a8 - 0x14c];
    u8 *mdl;
    u8 pad1ac[0x1f8 - 0x1ac];
    u16 f1f8;
    u8 pad1fa[0x214 - 0x1fa];
};

struct Pal {
    u16 id;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
};

struct Desc {
    u16 *parts;
    u16 f4;
    u16 cnt;
};

struct Sel {
    u8 id;
    u8 v[5];
};

struct Obj {
    s32 vt;
    s32 id;
    Thing *things[6];
    void *anims[6];
    Pal *pal;
    void *f3c;
};

extern "C" {
extern const Sel data_02121eb4[12];
extern u8 *data_0213e434;
u16 func_02088280(s32);
void *func_0204688c(s32, s32, s32);
void func_020d9bb4(void *, u16);
u16 func_02088240(s32);
Thing *func_02011b64(void *);
Desc *func_02088200(s32, s32);
void func_0201180c(void *, s32, u16, void *);
void func_020117d0(void *, s32);
void func_020f0e2c(void *, s32, u32);
void func_020f0dbc(void *, s32, u32);
u16 func_0208822c(s32);
void func_02011090(void *, s32, s32, s32, s32);
void *func_020b8d80(void *, void *);
void func_020b8c18(void *);
void func_020b8cb4(void *);
void func_020844c4(Obj *);
u16 func_0208826c(s32);
s32 func_02064644(void *, s32);
void *func_020445d8(u16);
void *func_02053128(void *, void *, u16);
s32 func_0204d1a0(void *);
u16 func_02088254(s32, s32);
void func_020d544c(u32);
void func_020a8068(s32, s32);
void func_020d508c(void);
}

static inline void *GetMdl(u8 *set) {
    return set + *(s32 *) (set + *(u16 *) (set + 0xe) + 0xc);
}

static inline u8 FindSel(s32 id) {
    u32 i;
    const Sel *p = data_02121eb4;
    for (i = 0; i < 12; i++, p++) {
        if (p->id == (u8) id) {
            u8 k = data_0213e434[0x2f78];
            u8 r = p->v[k];
            if (id == 0x13 && k == 3 && func_02064644(data_0213e434, 0x2f)) {
                r = p->v[4];
            }
            return r;
        }
    }
    return 1;
}

extern "C" void func_02084894(Obj *o) {
    u16 i;
    u32 bgm;

    if (func_02088280(o->id) != 0xffff) {
        Pal *p = (Pal *) func_0204688c(0x14, 3, 4);
        if (p != 0) {
            u16 id = func_02088280(o->id);
            p->f8  = 0;
            p->fc  = 0;
            p->f10 = 0;
            func_020d9bb4(p, id);
        }
        o->pal = p;
    }
    for (i = 0; i < func_02088240(o->id); i++) {
        void *t = func_0204688c(0x214, 3, 4);
        if (t != 0) {
            t = func_02011b64(t);
        }
        o->things[i] = (Thing *) t;
        func_0201180c(o->things[i], 3, i, func_02088200(o->id, i));
        o->things[i]->flags &= ~4;
        o->things[i]->flags |= 0x20040;
        func_020117d0(o->things[i], 0);
        func_020f0e2c(GetMdl(o->things[i]->mdl), 1, 0x40);
        func_020f0e2c(GetMdl(o->things[i]->mdl), 1, 0x80);
        func_020f0dbc(GetMdl(o->things[i]->mdl), 1, 0x3f000000);
        if (i == func_0208822c(o->id)) {
            o->things[i]->flags |= 0x10000;
            func_020f0e2c(GetMdl(o->things[i]->mdl), 0, 0x400);
        }
        if (func_02088200(o->id, i)->cnt != 0) {
            s32 n = func_02088200(o->id, i)->cnt;
            s32 j;
            o->things[i]->f1f8 &= ~0x40;
            for (j = 0; j < n; j++) {
                func_02011090(o->things[i], func_02088200(o->id, i)->parts[j * 3], 1, 1, 0);
            }
        }
        if (func_02088200(o->id, i)->parts[2] != 0xffff) {
            void *a = func_0204688c(0x10, 3, 4);
            if (a != 0) {
                a = func_020b8d80(a, o->things[i]->f14c);
            }
            o->anims[i] = a;
            func_020b8c18(o->anims[i]);
            func_020b8cb4(o->anims[i]);
        }
    }
    func_020844c4(o);
    if (func_0208826c(o->id) != 0xffff) {
        void *q = func_0204688c(0x18, 3, 4);
        if (q != 0) {
            u8 s = FindSel(o->id);
            q    = func_02053128(q, func_020445d8(func_0208826c(o->id)), s);
        }
        o->f3c = q;
    }
    bgm = data_0213e434[o->id + 0x449c];
    if (*(u32 *) data_0213e434 & 0x20) {
        bgm = 0x16;
    } else if (bgm == 0x2a) {
        bgm = func_02088254(o->id, func_0204d1a0(data_0213e434 + 0x47f0));
    }
    if (bgm < 0x2a) {
        func_020d544c(bgm);
    } else if (bgm > 0x2a) {
        func_020a8068(bgm - 0x2b, 0);
    } else {
        func_020d508c();
    }
}
