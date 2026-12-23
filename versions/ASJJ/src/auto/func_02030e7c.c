/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[0xc];
    u16 kind;
    u8 padE[0x16];
    u8 list[0x54];
    Vec pos;
} Ent;

typedef struct {
    s32 id;
    Vec pos;
} Node;

typedef struct {
    u8 base[0x10];
    Ent *ent;
    u16 kind;
    s32 val;
} M21;

typedef struct {
    u8 base[0x20];
    Ent *ent;
    u8 pad24[0xc];
    u16 anim;
    u8 pad32;
    u8 f33;
    u8 pad34[4];
    u8 f38;
    u8 pad39[3];
} M03;

typedef struct {
    u8 base[0x10];
    Vec pos;
    u8 pad1c[0x14];
} M10;

typedef struct {
    u8 base[0x10];
    Vec pos;
    s32 scale;
    u8 pad20[0xc];
} M06;

typedef struct {
    u8 base[0x10];
    Vec pos;
    u8 pad1c[0x18];
} M1b;

typedef struct {
    u8 base[0x12];
    u16 snd;
    u8 pad14[4];
    Vec pos;
    void *handle;
} M2d;

typedef struct {
    u8 base[0x10];
    Ent *ent;
    s32 mode;
    u8 on;
    u8 pad19[3];
} M36;

typedef struct {
    u8 base[0x10];
    s32 val;
    u8 pad14[8];
} M26;

typedef struct {
    u8 base[0x1c];
    u16 f1c;
    u8 pad1e[6];
    s32 f24;
    s32 f28;
    u8 pad2c[4];
    u16 f30;
    u8 pad32[6];
    u8 f38;
    u8 pad39[0x13];
} M08;

typedef struct {
    void *vt;
    Ent *ent;
    u8 pad8[0x20];
    Ent *target;
    u8 state;
    u8 next;
    u8 pad2e[2];
    u8 handle[4];
} Obj;

void func_020117e8(Ent *, s32, void *, s32);
void func_02018ac4(void *);
void func_02019ccc(void *);
void func_0201a48c(void *);
void func_0201c9f0(void *);
void func_0201cc1c(void *);
void func_0201d10c(void *);
void func_020269fc(void *);
void func_02026c30(void *);
void func_02027708(void *);
void func_02028774(void *);
Node *func_0200b828(void *, s32, s32);
u32 func_0200aac4(Ent *, s32);

s32 func_02030e7c(Obj *o, s32 msg, u32 arg) {
    struct {
        s32 s0, s1;
        Vec v[7];
        M21 m21;
        M03 m03;
        M10 m10;
        M06 m06;
        M1b m1b;
        M2d m2d;
        M36 m36;
        M26 m26;
        M08 m08;
    } f;
    Vec *p;
    s32 t;

    switch (msg) {
        case 0xa:
            o->target = (Ent *) arg;
            func_020269fc(&f.m08);
            func_02027708(&f.m21);
            func_0201d10c(&f.m03);
            func_02019ccc(&f.m10);
            func_0201a48c(&f.m06);
            func_0201c9f0(&f.m1b);
            func_02028774(&f.m2d);
            func_0201cc1c(&f.m36);
            func_02026c30(&f.m26);
            f.m26.val = 0;
            func_020117e8(o->target, 0x26, &f.m26, 0);
            f.m36.mode = 4;
            f.m36.on   = 1;
            f.m36.ent  = o->target;
            func_020117e8(o->target, 0x36, &f.m36, 0);

            p           = &func_0200b828(o->ent->list, 2, 0)->pos;
            t           = p->x;
            f.v[0].x    = t;
            f.m06.pos.x = t;
            t           = p->y;
            f.v[0].y    = t;
            f.m06.pos.y = t;
            t           = p->z;
            f.v[0].z    = t;
            f.m06.pos.z = t;
            f.s0        = 0x800;
            f.s1        = 0x800;
            f.m06.scale = 0x800;
            func_020117e8(o->target, 6, &f.m06, 0);

            f.m21.ent  = o->ent;
            f.m21.kind = 0x3b;
            f.m21.val  = 2;
            func_020117e8(o->target, 0x21, &f.m21, 0);

            f.m03.ent  = o->ent;
            f.m03.anim = 0x135;
            f.m03.f33  = 0;
            f.m03.f38  = 1;
            func_020117e8(o->target, 3, &f.m03, 0);

            f.m2d.snd   = 0xdb;
            p           = &o->ent->pos;
            t           = p->x;
            f.v[1].x    = t;
            f.m2d.pos.x = t;
            t           = p->y;
            f.v[1].y    = t;
            f.m2d.pos.y = t;
            t           = p->z;
            f.v[1].z    = t;
            f.m2d.pos.z = t;
            func_020117e8(o->target, 0x2d, &f.m2d, 0);

            f.m03.f33  = 0;
            f.m03.anim = 0x52;
            f.m03.ent  = o->target;
            func_020117e8(o->target, 3, &f.m03, 0);

            f.m2d.snd    = 0x2a0;
            f.m2d.handle = o->handle;
            func_020117e8(o->target, 0x2d, &f.m2d, 0);

            f.m08.f1c = 0x1fe;
            f.m08.f38 = 1;
            f.m08.f28 = 1;
            f.m08.f24 = 5;
            if (o->target->kind == 1) {
                f.m08.f30 = 0x3f;
            } else {
                f.m08.f30 = func_0200aac4(o->target, 0);
            }
            func_020117e8(o->target, 8, &f.m08, 0);

            f.m03.ent  = o->ent;
            f.m03.anim = 0xc9;
            f.m03.f38  = 0;
            f.m03.f33  = 1;
            func_020117e8(o->target, 3, &f.m03, 0);

            f.m2d.snd    = 0xdc;
            p            = &o->ent->pos;
            t            = p->x;
            f.v[2].x     = t;
            f.m2d.pos.x  = t;
            t            = p->y;
            f.v[2].y     = t;
            f.m2d.pos.y  = t;
            t            = p->z;
            f.v[2].z     = t;
            f.m2d.pos.z  = t;
            f.m2d.handle = 0;
            func_020117e8(o->target, 0x2d, &f.m2d, 0);

            p            = &o->ent->pos;
            t            = p->x;
            f.v[3].x     = t;
            f.m2d.pos.x  = t;
            t            = p->y;
            f.v[3].y     = t;
            f.m2d.pos.y  = t;
            t            = p->z;
            f.v[3].z     = t;
            f.m2d.pos.z  = t;
            f.m2d.handle = o->handle;
            f.m2d.snd    = 0x10f;
            func_020117e8(o->target, 0x2d, &f.m2d, 0);

            f.m03.f33  = 0;
            f.m03.anim = 0x52;
            f.m03.ent  = o->target;
            func_020117e8(o->target, 3, &f.m03, 0);

            p           = &o->ent->pos;
            t           = p->x;
            f.v[4].x    = t;
            f.m10.pos.x = t;
            t           = p->y;
            f.v[4].y    = t;
            f.m10.pos.y = t;
            t           = p->z;
            f.v[4].z    = t;
            f.m10.pos.z = t;
            func_020117e8(o->target, 0x10, &f.m10, 0);

            p           = &func_0200b828(o->ent->list, 2, 1)->pos;
            t           = p->x;
            f.v[5].x    = t;
            f.m06.pos.x = t;
            t           = p->y;
            f.v[5].y    = t;
            f.m06.pos.y = t;
            t           = p->z;
            f.v[5].z    = t;
            f.m06.pos.z = t;
            func_020117e8(o->target, 6, &f.m06, 0);

            f.m21.ent  = o->ent;
            f.m21.kind = 0x3b;
            f.m21.val  = 1;
            func_020117e8(o->target, 0x21, &f.m21, 0);

            f.m36.on = 0;
            func_020117e8(o->target, 0x36, &f.m36, 0);
            func_020117e8(o->target, 0x10, &f.m10, 0);

            p           = &func_0200b828(o->ent->list, 2, 0)->pos;
            t           = p->x;
            f.v[6].x    = t;
            f.m1b.pos.x = t;
            t           = p->y;
            f.v[6].y    = t;
            f.m1b.pos.y = t;
            t           = p->z;
            f.v[6].z    = t;
            f.m1b.pos.z = t;
            func_020117e8(o->target, 0x1b, &f.m1b, 0);

            func_02018ac4(&f.m26);
            func_02018ac4(&f.m36);
            func_02018ac4(&f.m2d);
            func_02018ac4(&f.m1b);
            func_02018ac4(&f.m06);
            func_02018ac4(&f.m10);
            func_02018ac4(&f.m03);
            func_02018ac4(&f.m21);
            func_02018ac4(&f.m08);
            return 2;
        case 0x3b:
            o->state = arg;
            switch (o->state) {
                case 0:
                    break;
                case 1:
                case 2:
                    o->next = 6;
                    break;
            }
            return 2;
        default:
            return 0;
    }
}
