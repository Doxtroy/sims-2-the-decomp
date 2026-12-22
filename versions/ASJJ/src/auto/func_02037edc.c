/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Item {
    u8 pad0[4];
    s32 flags;
    u8 pad8[2];
    u16 h;
    u16 w;
} Item;

typedef struct Sub {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    Item *item;
} Sub;

typedef struct Obj {
    u8 pad0[4];
    s32 id;
    u8 pad8[0x24];
    s32 saved;
    u8 pad30[4];
    Sub *sub;
} Obj;

typedef struct G {
    u8 pad0[0x264];
    s32 state;
    s32 prev;
} G;

Item *func_02086d00(s32, s32, s32, s32, s32, s32, s32);
void func_020bb040(void);
s32 func_ov001_021496ac(Item *);
extern G data_02139a94;
extern s32 data_0213e0a8;

static inline void SetState(s32 s) {
    data_02139a94.prev  = data_02139a94.state;
    data_02139a94.state = s;
    func_020bb040();
}

s32 func_02037edc(Obj *o, s32 arg1) {
    Item *item;
    volatile s32 scale;

    scale = 0x384000;
    item  = func_02086d00(data_0213e0a8, o->id, -1, -1, 0x384000, -1, 1);
    if (arg1 == 0 && o->sub != NULL) {
        if (data_02139a94.state != 5 && item != NULL && (item->flags & 1) == 1 && func_ov001_021496ac(item) != 0) {
            o->sub->item = item;
            o->saved     = data_02139a94.state;
            SetState(5);
            o->sub->f8 = o->sub->item->w;
            o->sub->f4 = o->sub->item->h;
        } else if (data_02139a94.state == 5 && o->sub->item != NULL) {
            o->sub->item = NULL;
            SetState(o->saved);
            o->sub->f4 = -1;
        }
    } else if (o->sub != NULL) {
        o->sub->item = NULL;
        SetState(o->saved);
        o->sub->f4 = -1;
    }
    return 0;
}
