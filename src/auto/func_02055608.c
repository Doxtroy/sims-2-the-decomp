/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Clr {
    u16 v;
} Clr;

typedef struct Pt {
    u16 x, y;
} Pt;

typedef struct C4 {
    u8 r, g, b, a;
} C4;

typedef struct Tbl {
    u16 c[12];
} Tbl;

extern u8 *data_02139fa4;
extern Tbl data_02131bb4;
extern Clr data_02131b14;
extern s32 data_027e0000;

void VBlankIntrWait(void);
void func_0203d078(s32 a);
void func_0203d208(s32 a, Clr c);
void func_0203e23c(s32 a, u16 b, s32 c, s32 d, s32 e, s32 f, Pt g, C4 h, s32 i);
void func_020d59bc(s32 a);

static inline void Toggle(void) {
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
}

static inline void SetClr(Clr c) {
    func_0203d078(1);
    func_0203d208(0, c);
}

static inline void InitC4(C4 *c) {
    c->r = 0;
    c->g = 0;
    c->b = 0;
    c->a = 0;
}

static inline void InitPt(Pt *p) {
    p->x = 0;
    p->y = 0;
}

void func_02055608(u8 *o) {
    Tbl tbl;
    Pt pt;
    C4 col;

    if (*(s32 *) (data_02139fa4 + 0xdf0) != 0x32) {
        return;
    }
    if (o[0x8d] == 0) {
        func_020d59bc(0xcc);
        return;
    }
    tbl = data_02131bb4;
    Toggle();
    VBlankIntrWait();
    if ((*(u8 **) (data_02139fa4 + 0xdac))[0x24] != 0) {
        SetClr(data_02131b14);
        (*(u8 **) (data_02139fa4 + 0xdac))[0x24] = 0;
    }
    {
        u8 *pc  = (u8 *) &col;
        u16 *pp = (u16 *) &pt;
        pc[0]   = 0;
        pc[1]   = 0;
        pc[2]   = 0;
        pc[3]   = 0;
        pp[0]   = 0;
        pp[1]   = 0;
    }
    func_0203e23c(0, tbl.c[*(u16 *) (o + 0xa)], 1, 0, 0, 0x100, pt, col, 0);
    Toggle();
    func_020d59bc(0x166);
}
