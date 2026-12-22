/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"
typedef struct Func020891ACFx {
    s32 v;
} Func020891ACFx;
typedef struct Func020891ACVec2 {
    Func020891ACFx x;
    Func020891ACFx y;
} Func020891ACVec2;
typedef struct Func020891ACSprite {
    u8 unk_00[0x50];
    Func020891ACVec2 unk_50;
} Func020891ACSprite;
typedef struct Func020891ACPanel {
    u8 unk_00[0x24];
    Func020891ACSprite *unk_24[15];
    Func020891ACSprite *unk_60;
    u8 unk_64[8];
    s32 unk_6C;
} Func020891ACPanel;
typedef struct Func020891ACObj {
    u8 unk_00[0xA];
    u16 unk_0A;
    u8 unk_0C[0x84];
    Func020891ACPanel *unk_90;
} Func020891ACObj;
typedef struct Func020891ACEntry {
    u8 unk_00[8];
    u16 unk_08;
} Func020891ACEntry;
void func_0203cc08(s32, s32);
u8 *func_0208afe8(s32);
u8 *func_02052258(s32);
void func_02051338(s32, s32, s32, u8 *, s32);
static inline s32 Func020891ACGet(Func020891ACFx a) {
    return a.v;
}
void func_020891ac(u8 *o) {
    Func020891ACObj *obj = (Func020891ACObj *) o;
    Func020891ACPanel *p;
    u16 idx;
    Func020891ACVec2 *src;
    Func020891ACVec2 *dst;
    idx = obj->unk_0A;
    p   = obj->unk_90;
    func_0203cc08(2, 0);
    func_02051338(1, 0x6b, 0x13, func_02052258(((Func020891ACEntry *) func_0208afe8(data_0212294c[idx]))->unk_08), 1);
    p->unk_6C = idx;
    src       = &p->unk_24[idx]->unk_50;
    dst       = &p->unk_60->unk_50;
    dst->x.v  = Func020891ACGet(src->x);
    dst->y.v  = Func020891ACGet(src->y);
}
