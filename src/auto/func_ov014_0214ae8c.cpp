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
extern H data_ov014_0214b2a0;
extern H data_ov014_0214b2a4;
extern BgCnt data_ov014_0214b2a8;
extern ItemFn data_ov014_0214b61c[];
extern ItemFn data_ov014_0214b524[];
extern ItemFn data_ov014_0214b514[];
extern ItemFn data_ov014_0214b504[];
extern ItemFn data_ov014_0214b4e4[];
extern ItemFn data_ov014_0214b4d4[];
extern u8 *data_02139fa4;

void func_0203cfb0(s32);
void func_0203cec4(s32);
void func_0203d208(s32, H);
void func_0203e23c(s32, s32, s32, s32, s32, s32, HH, B4, s32);
ItemB *func_0204688c(s32, s32, s32);
void func_02051b80(BgCnt);
void func_0203cd00(BgCnt *);
void func_02051a50(s32, s32, s32);
u8 *func_02052258(s32);
s32 func_02051338(s32, s32, s32, u8 *, s32);
void func_02058b3c(u8 *);

void func_ov014_0214ae8c(Obj *o) {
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

    func_0203cfb0(0);
    func_0203cec4(0x1000);
    func_0203d208(2, data_ov014_0214b2a0);
    pb    = (u8 *) &fr.bb1;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh1;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(2, 0x1808, 0, 0, 0, 0x100, fr.hh1, fr.bb1, 0);
    func_0203d208(3, data_ov014_0214b2a4);
    pb    = (u8 *) &fr.bb2;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &fr.hh2;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(3, 0x1807, 0x2bd, 0, 0, 0x100, fr.hh2, fr.bb2, 0);
    r     = 1;
    fr.bg = data_ov014_0214b2a8;
    it    = func_0204688c(0x20, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b61c;
        it->id          = 5;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b524;
    }
    o->items[0] = it;
    it          = func_0204688c(0x1c, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b61c;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b514;
    }
    o->items[1] = it;
    it          = func_0204688c(0x24, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b61c;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b504;
    }
    o->items[2] = it;
    it          = func_0204688c(0x38, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b61c;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b4e4;
    }
    o->items[3] = it;
    it          = func_0204688c(0x20, 0, 4);
    if (it != NULL) {
        *(ItemFn **) it = data_ov014_0214b61c;
        it->id          = 0;
        it->owner       = o;
        *(ItemFn **) it = data_ov014_0214b4d4;
    }
    o->items[4] = it;
    for (i = 0; i < 5; i++) {
        func_02051b80(fr.bg);
        func_0203cd00(&fr.bg);
        func_02051a50(3, 0, 0);
        if (i != 0) {
            r = func_02051338(r, 0x80, 10, func_02052258(i + 0x7c5), 1);
        }
        r = o->items[i]->f0(r);
        fr.bg.scr++;
    }
    g                    = data_02139fa4;
    *(s32 *) (g + 0xd90) = 0;
    *(s32 *) (g + 0xd94) = 5;
    *(s32 *) (g + 0xd98) = fr.bg.scr;
    *(s32 *) (g + 0xda0) = 0xf;
    *(s32 *) (g + 0xd9c) = 0;
    g[0xda4]             = 1;
    g[0xda5]             = 0;
    *(s32 *) (g + 8)     = 0;
    func_02058b3c(g);
    *(u16 *) 0x04001050 = 0xc52;
    *(u16 *) 0x04001052 = 0x10;
    o->idx              = 0;
    o->state            = 2;
    o->cur              = 0;
    o->total            = 0x10;
}
}
