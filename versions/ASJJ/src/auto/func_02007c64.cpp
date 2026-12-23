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

struct Item {
    u16 id;
};

struct Spr {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x50 - 4];
    Fx32 x;
    Fx32 y;
    u8 pad58[0xc];
    Fx32 z;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *it);
    virtual void Remove(Item *it);
    u8 pad4[0x34 - 4];
};

struct Slot {
    Item *item;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x24];
    List l24;
    List l58;
    List l8c;
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2c4 - 0x250];
    s8 sel[5];
    u8 pad2c9[3];
    s32 score[2];
    u8 pad2d4[0x2e8 - 0x2d4];
    s32 f2e8;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 state;
    u8 side;
    u8 f2f2;
    u8 pad2f3;
    u8 mode;
    u8 f2f5;
    u8 f2f6;
    u8 pad2f7[3];
    u8 f2fa;
    u8 pad2fb;
    u8 f2fc[8];
    u8 f304;
    u8 f305;
    u8 pad306[0x380 - 0x306];
    Spr *spr;
};

extern "C" {
extern u8 data_021172b0[];
void func_020074e4(Self *o);
u8 func_0204ca7c(s32);
void func_02006444(Self *o, u16 id);
void func_02007810(Self *o, s32 id, u32 n, u8 flag);
void *func_020468a0(s32, s32, s32);
Spr *func_020170bc(void *, s32);
void func_02049b14(Spr *, s32);
void func_02016700(Spr *, void *);
void func_0201689c(Spr *, s32);

void func_02007c64(Self *o, Slot *tbl, u8 sel) {
    s32 ret = -1;
    u16 id  = tbl[sel].item->id;
    u8 i;
    void *p;

    if (id == 8) {
        ret = id;
        o->l8c.Add(tbl[sel].item);
        if (tbl[sel].spr != NULL) {
            if (tbl[sel].spr != NULL) {
                tbl[sel].spr->f1();
            }
        }
        tbl[sel].item = 0;
        tbl[sel].spr  = 0;
        tbl[sel].flag = 0;
        o->state      = 5;
        o->f2e8       = 10;
        o->f2f6       = 2;
        o->sel[0]     = sel;
        for (i = 1; i < 5; i++) {
            o->sel[i] = -1;
        }
    } else if (id == 0x12) {
        ret = id;
        o->l8c.Add(tbl[sel].item);
        if (tbl[sel].spr != NULL) {
            if (tbl[sel].spr != NULL) {
                tbl[sel].spr->f1();
            }
        }
        tbl[sel].item = 0;
        tbl[sel].spr  = 0;
        tbl[sel].flag = 0;
        o->state      = 9;
        o->f2e8       = 10;
        o->f2f6       = 2;
        o->sel[0]     = sel;
        for (i = 1; i < 5; i++) {
            o->sel[i] = -1;
        }
    } else if (id == 0x11) {
        ret = id;
        o->l8c.Add(tbl[sel].item);
        if (tbl[sel].spr != NULL) {
            if (tbl[sel].spr != NULL) {
                tbl[sel].spr->f1();
            }
        }
        tbl[sel].item = 0;
        tbl[sel].spr  = 0;
        tbl[sel].flag = 0;
        func_020074e4(o);
        o->state = 4;
        o->f2f6  = 2;
        if (o->f2fa == 0) {
            o->f2f5 = func_0204ca7c(2);
        }
        if (o->mode == 0) {
            o->f2f5 = func_0204ca7c(2);
        }
        o->sel[0] = sel;
        for (i = 1; i < 5; i++) {
            o->sel[i] = -1;
        }
    } else if (id <= 7) {
        u8 n = 0;
        for (i = 0; i < 5; i++) {
            o->sel[i] = -1;
        }
        for (i = 0; i < 10; i++) {
            if (tbl[i].item != NULL && tbl[i].flag != 0) {
                o->sel[n] = i;
                n++;
            }
        }
        if (n >= 3) {
            u16 t;
            ret = tbl[sel].item->id;
            o->score[o->side] += n * 10;
            o->f2fc[tbl[sel].item->id] = 1;
            t                          = tbl[sel].item->id;
            for (i = 0; i < 10; i++) {
                if (tbl[i].item != NULL && tbl[i].flag != 0) {
                    o->l8c.Add(tbl[i].item);
                    if (tbl[i].spr != NULL) {
                        if (tbl[i].spr != NULL) {
                            tbl[i].spr->f1();
                        }
                    }
                    tbl[i].item = 0;
                    tbl[i].spr  = 0;
                    tbl[i].flag = 0;
                }
            }
            func_02006444(o, t);
            func_02007810(o, t, n, 0);
            o->state = 3;
            o->f2f6  = 2;
        }
    } else if (id >= 9 && id <= 0x10) {
        if (o->f2fc[id - 9] == 1) {
            ret = id;
            o->score[o->side] += 0x14;
            o->l8c.Add(tbl[sel].item);
            if (tbl[sel].spr != NULL) {
                if (tbl[sel].spr != NULL) {
                    tbl[sel].spr->f1();
                }
            }
            tbl[sel].item = 0;
            tbl[sel].spr  = 0;
            tbl[sel].flag = 0;
            func_02007810(o, id, 1, 1);
            o->state  = 3;
            o->f2f6   = 2;
            o->sel[0] = sel;
            for (i = 1; i < 5; i++) {
                o->sel[i] = -1;
            }
        }
    }
    if (ret == -1) {
        return;
    }
    if (((o->side == 0 || o->f2f2 == 1) && o->mode == 0) || (o->side == 0 && o->mode == 1) || (o->side == 1 && o->mode == 2)) {
        o->f305 = 1;
        p       = func_020468a0(0x74, 0, 4);
        if (p != NULL) {
            p = func_020170bc(p, 0);
        }
        o->spr = (Spr *) p;
        if (ret >= 9 && ret <= 0x10) {
            func_02049b14(o->spr, 2);
        } else {
            func_02049b14(o->spr, 1);
        }
        func_02016700(o->spr, data_021172b0 + ret * 8);
        func_0201689c(o->spr, 1);
        o->spr->x = Fx32(0x19000);
        o->spr->y = Fx32(0x5000);
        o->spr->z = Fx32(-0x4000);
    }
}
}
