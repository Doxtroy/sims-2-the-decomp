/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Info {
    u8 pad[0xa];
    u16 a;
    u16 b;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 f4(s32 i);
    virtual void f5();
    virtual void f6();
    virtual Info *f7();
    u8 pad4[0x18];
    u8 ready;
};

struct Holder {
    u8 pad[0x130];
    VA *p;
};

struct Entry {
    Holder *h;
    s32 type;
};

struct Spr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Show();
    virtual void Act();
    u32 flags;
    u8 pad8[0xc];
    u32 attr;
    u8 pad18[0x7c];
    u8 f94;
    u8 on;
};

struct Ctx {
    u8 pad[0x6c];
    s32 mode;
};

struct Self {
    u8 pad0[0xc];
    Ctx *ctx;
    u8 pad10[0x5c];
    Spr *b[4];
    s32 n;
    u8 pad80[4];
    u8 f84;
    u8 pad85[0x27b];
    Entry *cur;
    Entry *prev;
    Entry *e308;
    Entry *e30c;
    u8 pad310[4];
    s32 state;
    s32 sel;
    u8 f31c;
    u8 f31d;
};

struct Cam {
    u8 pad[0x10];
    Vec3 v;
};

struct Game {
    u8 pad[0xf8];
    Cam *cam;
};

struct Pad {
    u16 f0;
    u16 trg;
    u16 f4;
    u16 rep;
};

struct Sys {
    u8 pad[8];
    s32 busy;
};

extern "C" {
s32 func_0200fb30(Cam *, s32, s32);
void func_02011080(Cam *, Holder *, s32);
void func_02016700(Spr *, void *);
void func_020d54a8(s32);
void func_020676ac(Ctx *, u16, u16);
void func_0206a29c(Self *);
void func_0206a45c(Self *);
extern Game *data_0213e0a8;
extern Pad *data_0213996c;
extern Sys *data_02139a84;
extern u8 data_0211f40c[];
extern u8 data_0211f414[];
}

static inline void Deselect(Spr *s) {
    if (s->on != 0) {
        s->on   = 0;
        s->attr = (s->attr & ~0xF000) | 0x1000;
        func_02016700(s, data_0211f40c);
    }
}

static inline void Select(Spr *s) {
    if (s->on == 0) {
        s->on   = 1;
        s->attr = (s->attr & ~0xF000) | 0x2000;
        func_02016700(s, data_0211f414);
        if ((s->flags & 1) == 1) {
            func_020d54a8(0x161);
        }
    }
}

extern "C" void func_0206a578(Self *o) {
    s32 i;
    u16 rep;

    if (o->ctx->mode == 2) {
        return;
    }
    if (o->state == 0) {
        if (o->cur == 0 || o->cur->h == 0 || o->cur->h->p == 0 || o->cur->h->p->ready == 0) {
            o->f31c = 0;
            func_0200fb30(data_0213e0a8->cam, o->f31c, 0);
            o->state = 2;
            if (o->sel < 0) {
                return;
            }
            o->b[o->sel]->Show();
            return;
        }
        i = o->sel;
        if ((data_0213996c->rep & 0x40) && o->n != 0 && o->f84 != 0) {
            do {
                if (--i < 0) {
                    i = o->n - 1;
                }
            } while (o->cur->h->p->f4(i) == 0);
        }
        if ((data_0213996c->rep & 0x80) && o->n != 0) {
            do {
                if (++i >= o->n) {
                    i = 0;
                }
            } while (o->cur->h->p->f4(i) == 0);
        }
        if (i != o->sel) {
            Deselect(o->b[o->sel]);
            Select(o->b[i]);
            o->sel = i;
        }
        rep = data_0213996c->rep;
        if ((rep & 0x20) && o->e30c != 0) {
            o->cur = o->e30c;
        } else if ((rep & 0x10) && o->e308 != 0) {
            o->cur = o->e308;
        }
        if (o->cur != o->prev) {
            if (o->sel >= 0) {
                Deselect(o->b[o->sel]);
            }
            func_020d54a8(0x16a);
            if (data_02139a84->busy == 0) {
                Entry *e = o->cur;
                VA *t;
                if (e == 0 || (t = e->h->p) == 0 || e->type == 2) {
                    func_020676ac(o->ctx, 0xFFFF, 0xFFFF);
                } else {
                    Info *r = t->f7();
                    func_020676ac(o->ctx, r->a, r->b);
                }
                func_0206a29c(o);
                func_0206a45c(o);
            } else {
                o->f31d = 1;
            }
            if (o->ctx->mode == 0) {
                func_02011080(data_0213e0a8->cam, o->cur->h, 0);
            }
            if (o->n != 0 && o->f84 != 0) {
                o->sel = 0;
                while (o->cur->h->p->f4(o->sel) == 0) {
                    o->sel++;
                }
                Select(o->b[o->sel]);
            } else {
                o->sel = -1;
            }
            o->prev = o->cur;
        }
        if (data_0213996c->trg & 1) {
            return;
        }
        o->f31c = 0;
        func_0200fb30(data_0213e0a8->cam, o->f31c, 0);
        o->state = 1;
        if (o->sel < 0) {
            return;
        }
        o->b[o->sel]->Show();
        o->b[o->sel]->Act();
    } else if (o->state == 1) {
        if (!(data_0213996c->trg & 1)) {
            return;
        }
        if (o->n == 0) {
            return;
        }
        if (o->f84 == 0) {
            return;
        }
        if (o->cur == 0 || o->cur->h == 0 || o->cur->h->p == 0 || o->cur->h->p->ready == 0) {
            return;
        }
        o->f31c = 1;
        func_0200fb30(data_0213e0a8->cam, o->f31c, 0);
        data_0213e0a8->cam->v = Vec3(0, 0, 0);
        if (o->ctx->mode == 0) {
            func_02011080(data_0213e0a8->cam, o->cur->h, 0);
        }
        o->state = 0;
        o->sel   = 0;
        while (o->cur->h->p->f4(o->sel) == 0) {
            o->sel++;
        }
        Select(o->b[o->sel]);
    } else if (o->state == 2) {
        if (!(data_0213996c->trg & 1)) {
            o->state = 1;
        }
    }
}
