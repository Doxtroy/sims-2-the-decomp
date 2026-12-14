/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Sprite {
    u32 pad0;
    u32 flags;
} Sprite;

typedef struct Touch {
    u8 bits;
    u8 pad1[0x29];
    u16 x;
    u16 y;
} Touch;

typedef struct Obj {
    u8 pad0[0x2f4];
    u8 f2f4;
    u8 pad2f5[2];
    s8 f2f7;
    u8 f2f8;
    s8 f2f9;
    u8 pad2fa[0x306 - 0x2fa];
    u8 f306;
    u8 f307;
    u8 pad308[0x3bc - 0x308];
    Sprite *s0;
    Sprite *s2;
    Sprite *s1;
    Sprite *s3;
    u8 pad3cc[0x3d6 - 0x3cc];
    u8 f3d6;
    u8 pad3d7[2];
    s8 f3d9;
} Obj;

void func_02008804(Obj *);
void func_0203cdd4(s32);
s32 *func_020480c4(s32, s32);
s32 func_020480d0(s32, s32);
void func_02048108(s32, s32, s32, s32, s32, s32);
void func_020c9ec0(void);
extern s32 data_02139fa4;
extern Touch *data_0213d95c;

void func_020038d4(Obj *o) {
    u32 x;
    u32 y;

    if (((u32) (data_0213d95c->bits << 27) >> 31) != 0 && o->f2f7 != 0 && o->f306 != 0 && o->f2f8 == 0) {
        func_02008804(o);
        if (o->f307 == 0) {
            o->f2f7 = 0;
            func_0203cdd4(3);
            o->f306 = 0;
            o->f2f9 = 0;
        }
        if (o->f307 != 0) {
            x = (u8) data_0213d95c->x;
            y = (u8) data_0213d95c->y;
            if (x >= 0x93 && x <= 0xb3 && y >= 0x4d && y <= 0x6d && o->f3d6 != 0) {
                o->s0->flags &= ~1;
                o->s1->flags &= ~1;
                o->s2->flags &= ~1;
                o->s3->flags &= ~1;
                o->f2f7 = 0;
                func_0203cdd4(3);
                o->f306 = 0;
                o->f2f9 = 0;
                o->f307 = 0;
            } else if ((x >= 0x4d && x <= 0x6d && y >= 0x4d && y <= 0x6d) || o->f3d6 == 0) {
                if (o->f3d6 != 0) {
                    o->s0->flags &= ~1;
                    o->s1->flags &= ~1;
                    o->s2->flags &= ~1;
                    o->s3->flags &= ~1;
                }
                o->f2f7 = 0;
                func_0203cdd4(3);
                o->f306 = 0;
                o->f2f9 = 0;
                if (o->f2f4 != 0 && o->f3d6 == 0) {
                    o->f3d9 = 1;
                } else {
                    o->f3d9 = 1;
                    if (func_020480d0(data_02139fa4, 0) == 2) {
                        func_02048108(data_02139fa4, 2, 0, 0xf, func_020480c4(data_02139fa4, 0)[2], 0);
                        func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
                    } else {
                        func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
                        func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
                    }
                    func_020c9ec0();
                }
            }
        }
    }
    if (o->f2f8 != 0) {
        o->f2f8 = 0;
    }
}
