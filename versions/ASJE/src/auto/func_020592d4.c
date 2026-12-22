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

extern u8 *data_0213e440;
extern u8 *data_0213e2f4;
extern s32 data_02139e64;

void func_0203cd5c(s32);
void func_0204ee78(u16, u16);
void func_02059c10(Obj *);
void func_02011090(void *, s32, s32, s32, s32);
void func_020519d8(s32, s32, s32);
void func_0204d0f0(void *, u8 *, s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);
void func_02050970(s32, s32);
u8 *func_020521e0(s32);
void func_0205cf74(Obj *, s32 *, u8 *);
void func_02059f38(Obj *, s32 *, u8 *);
void func_0205bd28(Obj *, s32 *, u8 *);
void func_0205c39c(Obj *, s32 *, u8 *);
void func_0205cc24(Obj *, s32 *, u8 *);
void func_0205b5c0(Obj *, s32 *, u8 *);
void func_0205a3bc(Obj *, s32 *, u8 *);
void func_0205b0b4(Obj *, s32 *, u8 *);
void func_0205abcc(Obj *, s32 *, u8 *);
void func_0205a7a8(Obj *, s32 *, u8 *);
void func_02048090(s32, s32, s32, s32, s32, s32);

static inline void Header(Obj *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        func_020519d8(5, 0, -1);
        func_0204d0f0(data_0213e2f4 + 0x47f0, buf, 0x1e);
        *y = func_020512c0(*y, 0xb2, 0x16, buf, 1);
        d  = data_0213e2f4 + 0x47f0;
        t  = *(s32 *) (d + 4);
        func_02050970(*(s32 *) (d + 8), 0);
        func_02050970(t, 1);
        *y = func_020512c0(*y, 0x70, 0x16, func_020521e0(0x83c), 1);
    }
    if ((u8) * (s32 *) (data_0213e2f4 + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) (data_0213e2f4 + 0x4804);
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

void func_020592d4(Obj *o) {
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
        func_0203cd5c(1);
    }
    if (o->f52 <= 6) {
        o->f54++;
        o->f54 = 0;
        o->f52++;
        func_0204ee78(16 - o->f52, o->f52);
    }
    func_02059c10(o);
    p = *(u8 **) (data_0213e440 + 0xf8);
    if (((Bits *) (p + 0x1f8))->b0 == 1) {
        func_02011090(p, 0xc6, 1, 1, 0);
    }
    switch (o->state) {
        case 0:
            Header(o, &y, buf);
            func_0205cf74(o, &y, buf);
            break;
        case 1:
            Header(o, &y, buf);
            func_02059f38(o, &y, buf);
            break;
        case 2:
            func_0205bd28(o, &y, buf);
            break;
        case 3:
            func_0205c39c(o, &y, buf);
            break;
        case 4:
            Header(o, &y, buf);
            func_0205cc24(o, &y, buf);
            break;
        case 5:
            Header(o, &y, buf);
            func_0205b5c0(o, &y, buf);
            break;
        case 6:
            Header(o, &y, buf);
            func_0205a3bc(o, &y, buf);
            break;
        case 7:
            Header(o, &y, buf);
            func_0205b0b4(o, &y, buf);
            break;
        case 9:
            Header(o, &y, buf);
            func_0205abcc(o, &y, buf);
            break;
        case 8:
            Header(o, &y, buf);
            func_0205a7a8(o, &y, buf);
            break;
        case 10:
            s = data_0213e2f4 + 0x3030;
            if (s[4] != 0) {
                *(u16 *) (s + 0x18c) = 0;
                s[0x18e]             = 0;
            }
            func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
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
