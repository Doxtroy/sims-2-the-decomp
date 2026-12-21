/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef enum {
    K14 = 0x14
} KE;
typedef struct {
    u8 f0;
    u8 unk_01[0x29];
    u16 h2a;
    u16 h2c;
} GS;
typedef struct {
    s32 w0;
    s32 w4;
} W2;
typedef struct {
    u8 unk_00[0x50];
    s32 x;
    s32 y;
} OB;
typedef enum {
    K28 = 0x28000
} E28;
typedef enum {
    K30 = 0x30000
} E30;
typedef struct {
    u16 *id;
    OB *o;
    s32 a, b, c;
} ENT;

extern GS *data_0213d95c;
void func_0200367c(u8 *, u16);

void func_0200270c(u8 *arg0) {
    volatile s32 fr[10]; /* volatile: frame slots the target stores and never reads */
    GS *g;
    u32 x;
    u32 y;
    u32 b1;
    u32 xa;
    u32 ya;
    u8 *tbl;
    u8 i;
    s32 sx;
    s32 sy;
    s32 e;
    volatile OB *o; /* volatile: target reloads o->x and o->y */
    E28 e28;
    E30 e30;
    ENT *en;
    KE k14;

    if (*(u8 *) (arg0 + 0x2f9) != 0) {
        return;
    }
    if (*(u8 *) (arg0 + 0x306) == 0) {
        g = data_0213d95c;
        if (((u32) (g->f0 << 27) >> 31) == 0) {
            return;
        }
        xa = (u8) g->h2a;
        ya = (u8) g->h2c;
        if (xa < 0x9a) {
            return;
        }
        if (xa > 0xca) {
            return;
        }
        if (ya < 3) {
            return;
        }
        if (ya > 0x1b) {
            return;
        }
        *(u8 *) (arg0 + 0x306) = 1;
        ((W2 *) *(u8 **) (arg0 + 0x378))->w4 |= 1;
        ((W2 *) *(u8 **) (arg0 + 0x37c))->w4 &= ~1;
        return;
    }
    if (((u32) (data_0213d95c->f0 << 27) >> 31) == 0) {
        return;
    }
    *(u8 *) (arg0 + 0x306) = 0;
    x                      = (u8) data_0213d95c->h2a;
    y                      = (u8) data_0213d95c->h2c;
    if (!(x >= 0x9a && x <= 0xba && y >= 3 && y <= 0x23)) {
        if (x >= 0x6c && y >= 5 && x <= 0x94 && y <= 0x35) {
            func_0200367c(arg0, 0x69b);
        } else if (x >= 0xd0 && y >= 5 && x <= 0xf8 && y <= 0x35) {
            func_0200367c(arg0, 0x69c);
        } else if (x <= 0x50 && y <= 0x36) {
            func_0200367c(arg0, 0x69a);
        } else if (x <= 0x50 && y <= 0x36) {
            func_0200367c(arg0, 0x69a);
        } else {
            b1 = *(u8 *) (arg0 + 0x2f2);
            if (!((b1 != 0 || *(u8 *) (arg0 + 0x2f1) != 0) && b1 == 0)) {
                tbl = arg0 + 0xc0;
                if ((*(u8 *) (arg0 + 0x2f1) == 1 && b1 == 1) || *(u8 *) (arg0 + 0x2f4) == 2) {
                    tbl = arg0 + 0x188;
                }
                sx  = x << 12;
                sy  = y << 12;
                i   = 0;
                e30 = K30;
                e28 = K28;
                k14 = K14;
                for (; i < 10; i++) {
                    en = (ENT *) (tbl + i * k14);
                    if (en->id != 0) {
                        o     = (volatile OB *) en->o; /* volatile: target reloads the fields */
                        e     = o->x;
                        fr[4] = e;
                        if (sx >= e) {
                            e     = o->y;
                            fr[5] = e;
                            if (sy >= e) {
                                fr[1] = e28;
                                fr[8] = e28;
                                e     = o->x + e28;
                                fr[0] = e;
                                fr[6] = e;
                                if (sx <= e) {
                                    fr[3] = e30;
                                    fr[9] = e30;
                                    e     = o->y + e30;
                                    fr[2] = e;
                                    fr[7] = e;
                                    if (sy <= e) {
                                        func_0200367c(arg0, *en->id + 0x6a0);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    ((W2 *) *(u8 **) (arg0 + 0x378))->w4 &= ~1;
    ((W2 *) *(u8 **) (arg0 + 0x37c))->w4 |= 1;
}
