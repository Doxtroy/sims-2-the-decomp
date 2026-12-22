/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;
typedef struct Params {
    u8 unk0[0x20];
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
} Params;
void func_01ffac40(void *, void *);
s32 func_01ffaf28(void *, s32, void *);
void func_0201b020(Params *);
void func_02018ac4(Params *);
void func_020117d8(s32, s32, Params *, void *);
void func_02018af0(void *, s32, s32, s32);

s32 func_02024a48(u8 *obj, u8 *arg1) {
    Params p;
    volatile Vec2 v;
    if (obj[0x34] == 0 && *(s32 *) (obj + 0x38) == 0) {
        func_01ffac40((u8 *) *(s32 *) (obj + 4) + 0xe0, obj);
        func_0201b020(&p);
        p.unk24 = 0;
        v.x     = 0x4CC;
        v.y     = 0x4CC;
        p.unk20 = 0x4CC;
        func_020117d8(*(s32 *) (obj + 4), 10, &p, obj);
        obj[0x34] = 1;
        func_02018ac4(&p);
    } else if (func_01ffaf28((u8 *) *(s32 *) (obj + 4) + 0xe0, 3, obj) == 0) {
        func_02018af0(arg1 + 0x128, 3, 0, 2);
    }
    return 0;
}
