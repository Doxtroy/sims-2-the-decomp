/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H;
typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Item {
    virtual s32 f0(s32);
};
struct ItemB : Item {
    s32 id;
    void *owner;
};
typedef void *ItemFn;

typedef struct {
    u8 pad[0x24];
    Item *items[5];
    s32 idx;
    s32 state;
    s32 cur;
    s32 total;
} Obj;

extern "C" {
extern H data_ov014_0214b160;
extern H data_ov014_0214b164;
extern BgCnt data_ov014_0214b168;
extern ItemFn data_ov014_0214b4dc[];
extern ItemFn data_ov014_0214b3e4[];
extern ItemFn data_ov014_0214b3d4[];
extern ItemFn data_ov014_0214b3c4[];
extern ItemFn data_ov014_0214b3a4[];
extern ItemFn data_ov014_0214b394[];
extern u8 *data_02139e64;

void func_0203cf38(s32);
void func_0203ce4c(s32);
void func_0203d190(s32, H);
void func_0203e1c4(s32, s32, s32, s32, s32, s32, HH, B4, s32);
ItemB *func_02046814(s32, s32, s32);
void func_02051b08(BgCnt);
void func_0203cc88(BgCnt *);
void func_020519d8(s32, s32, s32);
u8 *func_020521e0(s32);
s32 func_020512c0(s32, s32, s32, u8 *, s32);
void func_02058ac4(u8 *);

void func_ov014_0214ad4c(Obj *o) {
    struct {
        BgCnt bg;
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;
    u8 *pb;
    u16 *ph;
    ItemB *it;
    s32 r;
    s32 i;
    u8 *g;

    func_0203cf38(0);
    func_0203ce4c(0x1000);
    func_0203d190(2, data_ov014_0214b160);
    pb    = (u8 *) &fr.bb1;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh1;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e1c4(2, 0x1808, 0, 0, 0, 0x100, fr.hh1, fr.bb1, 0);
    func_0203d190(3, data_ov014_0214b164);
    pb    = (u8 *) &fr.bb2;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh2;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e1c4(3, 0x1807, 0x2bd, 0, 0, 0x100, fr.hh2, fr.bb2, 0);
    r     = 1;
    fr.bg = data_ov014_0214b168;
    it    = func_02046814(0x20, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b4dc;
        it->id          = 5;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b3e4;
    }
    o->items[0] = it;
    it          = func_02046814(0x1c, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b4dc;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b3d4;
    }
    o->items[1] = it;
    it          = func_02046814(0x24, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b4dc;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b3c4;
    }
    o->items[2] = it;
    it          = func_02046814(0x38, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b4dc;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b3a4;
    }
    o->items[3] = it;
    it          = func_02046814(0x20, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b4dc;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b394;
    }
    o->items[4] = it;
    for (i = 0; i < 5; i++) {
        func_02051b08(fr.bg);
        func_0203cc88(&fr.bg);
        func_020519d8(3, 0, 0);
        if (i != 0) {
            r = func_020512c0(r, 0x80, 10, func_020521e0(i + 0x7c5), 1);
        }
        r = o->items[i]->f0(r);
        fr.bg.scr++;
    }
    g                    = data_02139e64;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = 5;
    *(s32 *) (g + 0xd98) = fr.bg.scr;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    g[0xda4]             = 1;
    g[0xda5]             = 0;
    *(s32 *) (g + 8)     = 0;
    func_02058ac4(g);
    *(u16 *) 0x04001050 = 0xc52;
    *(u16 *) 0x04001052 = 0x10;
    o->idx              = 0;
    o->state            = 2;
    o->cur              = 0;
    o->total            = 0x10;
}
}
