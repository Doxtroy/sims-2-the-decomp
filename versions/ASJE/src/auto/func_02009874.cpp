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

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[0x48];
    Fx32 x;
    Fx32 y;
};

struct Str {
    char *s;
};

struct O {
    u8 pad0[0x2cc];
    s32 f2cc;
    s32 f2d0;
    u8 pad2d4[8];
    s32 f2dc;
    s32 f2e0;
    s32 f2e4;
    s32 f2e8;
    u8 pad2ec[3];
    u8 f2ef;
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[6];
    u8 f2fb;
    u8 f2fc[8];
    u8 pad304;
    u8 f305;
    u8 pad306[2];
    char s308[0x18];
    char s320[0x18];
    s32 f338[5];
    s32 f34c;
    Spr *s350;
    Spr *s354;
    Spr *s358;
    Spr *s35c;
    Spr *s360;
    u8 pad364[4];
    Spr *s368;
    Spr *s36c;
    Spr *s370;
    Spr *s374;
    Spr *s378;
    Spr *s37c;
    u8 pad380[4];
    s32 f384[8];
    s32 f3a4;
    s32 f3a8;
    Spr *s3ac;
    Spr *s3b0;
    Spr *s3b4;
    Spr *s3b8;
    Spr *s3bc;
    Spr *s3c0;
    Spr *s3c4;
    Spr *s3c8;
    s32 f3cc;
    s32 f3d0;
};

extern "C" {
void func_020d5434(void);
void func_020d5310(s32);
void func_02009474(O *);
void func_0200962c(O *);
void func_02009240(O *);
void func_0200a380(O *);
void func_020519d8(s32, s32, s32);
void *func_02046814(s32, s32, s32);
Spr *func_020170c4(void *, s32);
void func_02049a88(Spr *, s32);
void func_02016708(Spr *, void *);
void func_020168a4(Spr *, s32);
void func_02016688(Spr *, u16, s32);
void func_0210a560(char *, const char *);
char *func_020521e0(s32);
Spr *func_02018578(Str *);
int func_02108100(char *, const char *, ...);
void func_02018520(Spr *, s32, s32);
s32 func_020c83c8(void);
void func_020165bc(Spr *, u8);
void func_02018554(Spr *, char *);
extern s32 data_027e0000;
extern char *data_0213e2f4;
extern u16 data_0211756c;
extern s32 data_021175b8[];
extern u8 data_0212f818[];
extern u8 data_0212f820[];
extern u8 data_0212f7a8[];
extern u8 data_0212f7f8[];
extern u8 data_0212f7c0[];
extern u8 data_0212f7e0[];
extern u8 data_0212f7d0[];
extern u8 data_0212f7c8[];
extern u8 data_0212f7b8[];
extern u8 data_0212f7b0[];
extern u8 data_0212f7d8[];
extern u8 data_02117578[];
extern char data_0212f878[];

void func_02009874(O *o) {
    Str t0;
    Str t1;
    Str t2;
    Str t3;
    Str t4;
    Str t5;
    char buf[0x1c];
    void *p;
    u8 i;

    o->f3a4 = 0;
    func_020d5434();
    func_020d5310(0x28);
    func_02009474(o);
    func_0200962c(o);
    func_02009240(o);
    o->f2ef = 2;
    func_0200a380(o);
    o->f2dc = -1;
    o->f2f0 = 7;
    o->f2fb = 0;
    o->f2e0 = -1;
    o->f2cc = 0;
    o->f2d0 = 0;
    o->f2e4 = 0;
    o->f2f1 = 0;
    o->f305 = 0;
    o->f2e8 = 10;
    for (i = 0; i < 8; i++) {
        o->f2fc[i] = 0;
    }
    func_020519d8(3, 0, 0);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s370 = (Spr *) p;
    func_02049a88(o->s370, 1);
    func_02016708(o->s370, data_0212f818);
    func_020168a4(o->s370, 1);
    o->s370->flags |= 0x10;
    o->s370->flags &= ~1;
    func_02016688(o->s370, data_0211756c, 0);
    o->s370->x = Fx32(0x19000);
    o->s370->y = Fx32(0x5000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s374 = (Spr *) p;
    func_02049a88(o->s374, 1);
    func_02016708(o->s374, data_0212f820);
    func_020168a4(o->s374, 1);
    o->s374->x = Fx32(0x6c000);
    o->s374->y = Fx32(0x5000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s37c = (Spr *) p;
    func_02049a88(o->s37c, 4);
    func_02016708(o->s37c, data_0212f7a8);
    func_020168a4(o->s37c, 1);
    o->s37c->x = Fx32(0x9a000);
    o->s37c->y = Fx32(0x3000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s378 = (Spr *) p;
    func_02049a88(o->s378, 3);
    func_02016708(o->s378, data_0212f7f8);
    func_020168a4(o->s378, 1);
    o->s378->x = Fx32(0x9a000);
    o->s378->y = Fx32(0x3000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3bc = (Spr *) p;
    func_02049a88(o->s3bc, 4);
    func_02016708(o->s3bc, data_0212f7c0);
    func_020168a4(o->s3bc, 0);
    o->s3bc->x = Fx32(0x5d000);
    o->s3bc->y = Fx32(0x5d000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3c0 = (Spr *) p;
    func_02049a88(o->s3c0, 3);
    func_02016708(o->s3c0, data_0212f7e0);
    func_020168a4(o->s3c0, 0);
    o->s3c0->x = Fx32(0x5d000);
    o->s3c0->y = Fx32(0x5d000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3c4 = (Spr *) p;
    func_02049a88(o->s3c4, 4);
    func_02016708(o->s3c4, data_0212f7d0);
    func_020168a4(o->s3c4, 0);
    o->s3c4->x = Fx32(0xa3000);
    o->s3c4->y = Fx32(0x5d000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3c8 = (Spr *) p;
    func_02049a88(o->s3c8, 3);
    func_02016708(o->s3c8, data_0212f7c8);
    func_020168a4(o->s3c8, 0);
    o->s3c8->x = Fx32(0xa3000);
    o->s3c8->y = Fx32(0x5d000);

    o->s3bc->flags &= ~1;
    o->s3c0->flags &= ~1;
    o->s3c4->flags &= ~1;
    o->s3c8->flags &= ~1;

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3b4 = (Spr *) p;
    func_02049a88(o->s3b4, 4);
    func_02016708(o->s3b4, data_0212f7b8);
    func_020168a4(o->s3b4, 1);
    o->s3b4->x = Fx32(0x9a000);
    o->s3b4->y = Fx32(0x24000);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3b0 = (Spr *) p;
    func_02049a88(o->s3b0, 3);
    func_02016708(o->s3b0, data_0212f7b0);
    func_020168a4(o->s3b0, 1);
    o->s3b0->x = Fx32(0x9a000);
    o->s3b0->y = Fx32(0x24000);

    o->f3a8 = 0;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    for (i = 0; i < 8; i++) {
        ((u32 *) (0x5000200 + data_027e0000 * 0x400))[i] = ((u32 *) (0x5000000 + data_027e0000 * 0x400))[i];
    }
    func_020519d8(3, 0, 0);
    o->f34c = 0;
    for (i = 0; i < 8; i++) {
        o->f384[i] = 0;
    }
    func_0210a560(o->s308, data_0213e2f4 + 0x53);
    func_0210a560(o->s320, func_020521e0(0x16e));
    func_020519d8(0, 0, 0);

    func_0210a560(buf, o->s308);
    t0.s    = buf;
    o->s350 = func_02018578(&t0);
    func_020168a4(o->s350, 1);
    func_0210a560(buf, o->s320);
    t1.s    = buf;
    o->s354 = func_02018578(&t1);
    func_020168a4(o->s354, 1);
    func_020519d8(3, 0, 0);
    func_02108100(buf, data_0212f878, o->f2cc);
    t2.s    = buf;
    o->s358 = func_02018578(&t2);
    func_020168a4(o->s358, 1);
    func_02108100(buf, data_0212f878, o->f2d0);
    t3.s    = buf;
    o->s35c = func_02018578(&t3);
    func_020168a4(o->s35c, 1);
    func_02108100(buf, data_0212f878, o->f2e4);
    t4.s    = buf;
    o->s368 = func_02018578(&t4);
    func_02108100(buf, func_020521e0(0x689));
    t5.s    = buf;
    o->s360 = func_02018578(&t5);
    func_020168a4(o->s360, 1);

    o->s350->x = Fx32(0xa000);
    o->s350->y = Fx32(0x3000);
    o->s354->x = Fx32(0x8c000);
    o->s354->y = Fx32(0x3000);
    o->s358->x = Fx32(0x53000);
    o->s358->y = Fx32(0x3000);
    o->s35c->x = Fx32(0xd3000);
    o->s35c->y = Fx32(0x3000);
    o->s368->x = Fx32(0x78000);
    o->s368->y = Fx32(0xaa000);
    o->s360->x = Fx32(0x80000);
    o->s360->y = Fx32(0x16000);
    func_02018520(o->s360, 0x80, 0x16);

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s36c = (Spr *) p;
    func_02049a88(o->s36c, 3);
    func_02016708(o->s36c, data_0212f7d8);
    o->s36c->flags |= 0x10;
    func_020168a4(o->s36c, 1);
    o->s36c->x = Fx32(0x5a000);
    o->s36c->y = Fx32(0x8c000);

    if (o->f2f4 != 0) {
        o->f3d0 = 0;
        p       = func_02046814(0x74, 0, 4);
        if (p != NULL) {
            p = func_020170c4(p, 0);
        }
        o->s3b8 = (Spr *) p;
        func_02049a88(o->s3b8, 7);
        func_02016708(o->s3b8, data_02117578);
        o->s3b8->flags |= 0x10;
        func_020168a4(o->s3b8, 1);
        o->s3b8->x = Fx32(0);
        o->s3b8->y = Fx32(0xb1000);
        o->f3cc    = 0;
        o->f3cc++;
        o->f3cc = 0;
        o->f3d0 = func_020c83c8();
        func_020165bc(o->s3b8, o->f3d0 + 1);
    } else {
        o->s3b8 = 0;
    }

    p = func_02046814(0x74, 0, 4);
    if (p != NULL) {
        p = func_020170c4(p, 0);
    }
    o->s3ac = (Spr *) p;
    func_02049a88(o->s3ac, 1);
    func_02016708(o->s3ac, data_0212f820);
    func_020168a4(o->s3ac, 1);
    o->s3ac->flags &= ~1;
    for (i = 0; i < 5; i++) {
        o->f338[i] = 0;
    }

    if ((o->f2f1 == 1 && o->f2f4 == 1) || (o->f2f1 == 0 && o->f2f4 == 2)) {
        func_02018554(o->s360, func_020521e0(data_021175b8[9]));
    } else if (o->f2f1 == 0 || o->f2f2 == 1) {
        func_02018554(o->s360, func_020521e0(data_021175b8[o->f2f0]));
    }
    func_02018520(o->s360, 0x80, 0x16);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}
}
