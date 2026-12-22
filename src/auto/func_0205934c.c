/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    u32 f4;
} Spr;

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 f27;
    u8 pad28[0x52 - 0x28];
    u16 f52;
    u16 f54;
    u8 pad56[0x78 - 0x56];
    Spr *f78;
    Spr *f7c;
    u8 pad80[0x88 - 0x80];
    u8 state;
    s8 f89;
    s8 f8a;
    u8 f8b;
    u8 pad8c[0x861 - 0x8c];
    u8 redraw;
} Obj;

typedef struct {
    u16 b0 : 1;
    u16 rest : 15;
} Bits;

extern u8 *data_0213e580;
extern u8 *data_0213e434;
extern s32 data_02139fa4;

void func_0203cdd4(s32);
void func_0204eef0(u16, u16);
void func_02059c88(Obj *);
void func_02011090(void *, s32, s32, s32, s32);
void func_02051a50(s32, s32, s32);
void func_0204d168(void *, u8 *, s32);
s32 func_02051338(s32, s32, s32, u8 *, s32);
void func_020509e8(s32, s32);
u8 *func_02052258(s32);
void func_0205cfec(Obj *, s32 *, u8 *);
void func_02059fb0(Obj *, s32 *, u8 *);
void func_0205bda0(Obj *, s32 *, u8 *);
void func_0205c414(Obj *, s32 *, u8 *);
void func_0205cc9c(Obj *, s32 *, u8 *);
void func_0205b638(Obj *, s32 *, u8 *);
void func_0205a434(Obj *, s32 *, u8 *);
void func_0205b12c(Obj *, s32 *, u8 *);
void func_0205ac44(Obj *, s32 *, u8 *);
void func_0205a820(Obj *, s32 *, u8 *);
void func_02048108(s32, s32, s32, s32, s32, s32);

static inline void Header(Obj *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        func_02051a50(5, 0, -1);
        func_0204d168(data_0213e434 + 0x47f0, buf, 0x1e);
        *y = func_02051338(*y, 0xb2, 0x16, buf, 1);
        d  = data_0213e434 + 0x47f0;
        t  = *(s32 *) (d + 4);
        func_020509e8(*(s32 *) (d + 8), 0);
        func_020509e8(t, 1);
        *y = func_02051338(*y, 0x70, 0x16, func_02052258(0x83c), 1);
    }
    if ((u8) * (s32 *) (data_0213e434 + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) (data_0213e434 + 0x4804);
        o->redraw = 1;
    }
}

static inline void SetFlag(Spr *s, u8 on) {
    if (on != 0) {
        s->f4 |= 1;
    } else {
        s->f4 &= ~1;
    }
}

void func_0205934c(Obj *o) {
    u8 redraw;
    u8 state;
    s32 y;
    u8 buf[512];
    u8 *p;
    u8 *s;

    redraw = o->redraw;
    y      = 1;
    state  = o->state;
    if (o->redraw != 0) {
        func_0203cdd4(1);
    }
    if (o->f52 <= 6) {
        o->f54++;
        o->f54 = 0;
        o->f52++;
        func_0204eef0(16 - o->f52, o->f52);
    }
    func_02059c88(o);
    p = *(u8 **) (data_0213e580 + 0xf8);
    if (((Bits *) (p + 0x1f8))->b0 == 1) {
        func_02011090(p, 0xc6, 1, 1, 0);
    }
    switch (o->state) {
        case 0:
            Header(o, &y, buf);
            func_0205cfec(o, &y, buf);
            break;
        case 1:
            Header(o, &y, buf);
            func_02059fb0(o, &y, buf);
            break;
        case 2:
            func_0205bda0(o, &y, buf);
            break;
        case 3:
            func_0205c414(o, &y, buf);
            break;
        case 4:
            Header(o, &y, buf);
            func_0205cc9c(o, &y, buf);
            break;
        case 5:
            Header(o, &y, buf);
            func_0205b638(o, &y, buf);
            break;
        case 6:
            Header(o, &y, buf);
            func_0205a434(o, &y, buf);
            break;
        case 7:
            Header(o, &y, buf);
            func_0205b12c(o, &y, buf);
            break;
        case 9:
            Header(o, &y, buf);
            func_0205ac44(o, &y, buf);
            break;
        case 8:
            Header(o, &y, buf);
            func_0205a820(o, &y, buf);
            break;
        case 10:
            s = data_0213e434 + 0x3030;
            if (s[4] != 0) {
                *(u16 *) (s + 0x18c) = 0;
                s[0x18e]             = 0;
            }
            func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
            break;
    }
    if (o->state != state) {
        o->redraw = 1;
        o->f89    = 0;
        o->f8a    = 0;
    }
    if (o->redraw != 0 && redraw != 0) {
        o->redraw = 0;
    }
    SetFlag(o->f78, o->f26);
    SetFlag(o->f7c, o->f27);
}
