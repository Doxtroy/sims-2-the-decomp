/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Child {
    u8 pad0[4];
    u32 flags;
    u8 pad1[0x130 - 8];
    VA *sub;
    u8 pad2[0x144 - 0x134];
    s32 snd;
};

struct Owner {
    u8 pad0[0x1c];
    Child *child[2];
    u8 pad1[0x78 - 0x24];
    s32 pos[3];
};

struct Obj {
    u8 pad0[0x13];
    u8 done;
    u8 pad1[0x28 - 0x14];
    u16 ids[2];
    Child *ptrs[2];
    u16 anim;
    u8 loop;
    u8 pad2;
    Owner *owner;
};

extern "C" {
void *func_0204688c(s32 size, s32 a, s32 b);
Child *func_02014c30(void *p, u16 id);
s32 func_020d5680(s32 a, s32 *pos);
void func_02011090(Child *c, s32 anim, s32 loop, s32 a, s32 b);

static inline void SetSnd(Owner *ow, s32 i, s32 k) {
    Child *ch = ow->child[i];
    ch->snd   = func_020d5680(k, ow->pos);
}

void func_0201d224(Obj *o) {
    s32 i;
    for (i = 0; i < 2; i++) {
        Child *c = o->owner->child[i];
        if (c != 0) {
            c->flags |= 0x82;
            if (o->owner->child[i]->sub != 0) {
                VA *s = o->owner->child[i]->sub;
                if (s != 0) {
                    s->f1();
                }
                o->owner->child[i]->sub = 0;
            }
            o->owner->child[i] = 0;
        }
        if (o->ids[i] != 0x14b) {
            void *m = func_0204688c(0x214, 0, 4);
            if (m != 0) {
                m = func_02014c30(m, o->ids[i]);
            }
            o->owner->child[i] = (Child *) m;
            if (o->ids[i] == 0x111) {
                SetSnd(o->owner, i, 0xd4);
            } else if (o->ids[i] == 0x110 || o->ids[i] == 0x10f || o->ids[i] == 0x113) {
                SetSnd(o->owner, i, 0x46);
            } else if (o->ids[i] == 0x114) {
                SetSnd(o->owner, i, 0xc8);
            }
        } else {
            if (o->ptrs[i] != 0) {
                o->owner->child[i] = o->ptrs[i];
            }
        }
        if (o->owner->child[i] != 0 && o->anim != 0x135) {
            func_02011090(o->owner->child[i], o->anim, o->loop != 0, 1, 0);
        }
    }
    o->done = 1;
}
}
