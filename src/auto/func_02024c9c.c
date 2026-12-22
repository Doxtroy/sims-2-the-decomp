/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Obj {
    void *vtbl;
    u8 *actor;
    u8 unk8[0x2c];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    s32 unk38;
    u8 unk3C[8];
    u8 unk44;
    u8 unk45;
    u8 unk46;
} Obj;
typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;
typedef struct Msg3 {
    u8 unk0[0x10];
    s32 unk10;
    u8 unk14[0x1c];
    u16 unk30;
    u8 unk32[0xa];
} Msg3;
typedef struct MsgD {
    u8 unk0[0x10];
    s32 unk10;
    s32 unk14;
} MsgD;
typedef struct MsgA {
    u8 unk0[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
} MsgA;
typedef struct Msg17 {
    u8 unk0[0x10];
    s32 unk10;
} Msg17;
typedef struct Icon {
    s32 unk0[10];
} Icon;
void func_01ffac40(void *, void *);
void func_020117d8(void *, s32, void *, void *);
void func_020117e8(void *, s32, void *, void *);
void func_02018acc(void *);
void func_02018af8(void *, s32, void *, s32);
void func_0201b038(void *);
void func_0201d124(void *);
s32 func_02024a00(Obj *, s32);
s32 func_02024ac4(Obj *, s32);
void func_020272e4(void *);
void func_02027db4(void *);
void func_020b9154(void *);
void func_020bbee0(void *, void *);
void func_020bd908(void *, s32, s32, s32, s32);
void func_020bdb24(void *);
void func_020bdb84(void *, s32);

s32 func_02024c9c(Obj *obj, s32 code, s32 arg) {
    volatile Vec2 v;
    Msg3 m3;
    MsgD mD;
    MsgA mA;
    Msg17 m17;
    Icon icon;
    switch (code) {
        case 3:
            return func_02024a00(obj, arg);
        case 0x5b:
            if (*(u16 *) (obj->actor + 0xa) == 0x35 && obj->unk46 == 0) {
                obj->unk46 = 1;
                func_0201d124(&m3);
                if (obj->unk44 != 0) {
                    m3.unk30 = 0x9f;
                } else {
                    m3.unk30 = 0xa2;
                }
                func_020117e8(obj->actor, 3, &m3, 0);
                if (obj->unk44 != 0) {
                    m3.unk30 = 0xa0;
                } else {
                    m3.unk30 = 0xa3;
                }
                func_020117e8(obj->actor, 3, &m3, 0);
                if (obj->unk44 != 0) {
                    m3.unk30 = 0x9e;
                } else {
                    m3.unk30 = 0xa1;
                }
                m3.unk10 = 0x48;
                func_020117e8(obj->actor, 3, &m3, 0);
                func_02018acc(&m3);
            }
            obj->unk36 = 0;
            return 0;
        case 8:
            if (*(u16 *) ((u8 *) arg + 0xc) == 1) {
                func_020272e4(&mD);
                func_01ffac40(obj->actor + 0xe0, obj);
                func_020b9154(obj->actor + 0x14c);
                mD.unk10 = 0;
                mD.unk14 = 0;
                func_020117e8(obj->actor, 0xd, &mD, obj);
                func_02018acc(&mD);
            }
            return 0;
        case 10:
            func_02018af8((u8 *) arg + 0x128, 0xc, obj->actor, 2);
            return 0;
        case 5:
            obj->unk38 = 0x64;
            return 0;
        case 0x1e:
            func_01ffac40(obj->actor + 0xe0, obj);
            func_0201b038(&mA);
            mA.unk24 = 0;
            v.x      = 0x4cc;
            v.y      = 0x4cc;
            mA.unk20 = 0x4cc;
            func_020117d8(obj->actor, 10, &mA, obj);
            func_02027db4(&m17);
            m17.unk10 = arg;
            func_020117e8(obj->actor, 0x17, &m17, obj);
            func_02018acc(&m17);
            func_02018acc(&mA);
            return 0;
        case 0x4a:
            return func_02024ac4(obj, arg);
        case 0x5a:
            if (*(u16 *) (obj->actor + 0xa) == 0x35 && obj->unk45 == 0 && arg == 0x13e) {
                func_020bdb84(&icon, 0xffff);
                func_020bd908(&icon, 0x7fb, 0x40, 0x40, 4);
                func_020bbee0(obj->actor + 0x1a4, &icon);
                obj->unk45                            = 1;
                (*(u8 **) (obj->actor + 0x130))[0x1e] = 1;
                func_020bdb24(&icon);
            }
            return 0;
        default:
            return 0;
    }
}
