/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u8 type;
    u8 pad;
} Ent;
typedef struct {
    u16 a;
    u16 b;
} P16;
typedef struct {
    u16 v;
} U16S;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} P8;
typedef struct {
    Ent *list;
    u8 count;
    u8 pad[3];
} Tbl;

void func_0208265c(void *, s32);
void func_020d54a8(void);
void *func_0208aebc(s32);
void *func_0208aeec(s32);
void *func_0208aed4(s32);
void func_0203e270(s32, s32, s32, s32, s32, s32, P16, P8, s32);
void func_02016700(void *, void *);
void func_0203c878(s32, s32, s32, s32, s32);
void func_02051dbc(U16S);
void func_02051b54(s32, s32, s32);
void func_02050a80(u8 *);
void func_020733e0(void *);
void func_0205095c(void);
void *func_020524a8(s32);
u16 func_0205134c(u16, s32, s32, void *, s32);
void *func_020826c8(void *);
s32 func_02051a84(void *, u8 *);
void func_0205161c(u16, s32, s32, s32, void *, s32);
void func_02084734(s32, s32);
void func_02001944(s32);
void func_0208474c(s32, s32);
void func_02001914(void);
void func_02064720(u8 *, s32, s32);

extern Tbl data_0211ec98[];
extern u8 *data_0213df5c;
extern u8 *data_0213e0a8;
extern u16 data_ov015_0214a4bc;
extern P16 data_ov015_0214a4e0;
extern Tbl data_ov015_0214a4e4;

s32 func_ov015_021497f0(u8 *arg0) {
    P16 cur = data_ov015_0214a4e0;
    Tbl loc = data_ov015_0214a4e4;
    P16 z16;
    P8 z8;
    u8 buf[0x200];
    u8 *pb;
    u16 *ph;
    Tbl *tp;
    s32 idx;
    u32 val;
    u32 ty;
    u8 *ent;
    void *s;

    loc.list = (Ent *) &cur;
    tp       = &loc;
    if (arg0[0x41] == 0) {
        tp = &data_0211ec98[*(u16 *) (arg0 + 0x34)];
    } else {
        cur.a          = *(u16 *) (arg0 + 0x34);
        *(u8 *) &cur.b = arg0[0x3C];
    }
    if (*(u16 *) (arg0 + 0x36) == 0) {
        ty = tp->list[*(u16 *) (arg0 + 0x36)].type;
        if (ty < 0x3F) {
            func_0208265c(data_0213df5c + 0x21e4 + ty * 0x2C, 0);
            func_020d54a8();
        }
    }
    if (*(u16 *) (arg0 + 0x36) < tp->count) {
        idx = *(u16 *) (arg0 + 0x36);
        val = tp->list[idx].id;
        if (arg0[0x3F] == 0) {
            if (*(u16 *) (arg0 + 0x34) == 0xBC) {
                idx = *(u16 *) ((u8 *) func_0208aebc(0x1B) + 0xA);
            } else {
                ty = tp->list[idx].type;
                if (ty == 0x40) {
                    idx = *(u16 *) ((u8 *) func_0208aeec(1) + 0xA);
                } else if (ty == 0x3F) {
                    idx = 0x1A5E;
                } else {
                    ent                   = data_0213df5c + 0x21e4 + ty * 0x2C;
                    *(s32 *) (ent + 0x14) = *(s32 *) (ent + 0x14) | 1;
                    idx                   = *(u16 *) ((u8 *) func_0208aed4(tp->list[*(u16 *) (arg0 + 0x36)].type) + 0xA);
                }
            }
            pb    = (u8 *) &z8;
            pb[0] = 0;
            pb[1] = 0;
            pb[2] = 0;
            pb[3] = 0;
            ph    = (u16 *) &z16;
            ph[0] = 0;
            ph[1] = 0;
            func_0203e270(2, idx, 1, 0x50, 0x50, 0xB0, z16, z8, 0);
        } else {
            ty = tp->list[idx].type;
            if (ty == 0x40) {
                func_02016700(*(void **) (arg0 + 0x30), func_0208aeec(1));
                ent                = *(u8 **) (arg0 + 0x30);
                *(s32 *) (ent + 4) = *(s32 *) (ent + 4) | 1;
            } else if (ty == 0x3F) {
                ent                = *(u8 **) (arg0 + 0x30);
                *(s32 *) (ent + 4) = *(s32 *) (ent + 4) & ~1;
            } else {
                func_02016700(*(void **) (arg0 + 0x30), func_0208aed4(ty));
                ent                = *(u8 **) (arg0 + 0x30);
                *(s32 *) (ent + 4) = *(s32 *) (ent + 4) | 1;
            }
        }
        func_0203c878(0, 1, 1, 0x1A, 0x1E);
        func_02051dbc(*(U16S *) &data_ov015_0214a4bc);
        func_02051b54(3, 0, 0);
        func_02050a80(data_0213df5c + 0x53);
        if (val == 0x545) {
            func_020733e0(data_0213df5c + 0x4200);
            func_0205095c();
        }
        if (*(u16 *) (arg0 + 0x34) == 0xBC) {
            *(u16 *) (arg0 + 0x3A) = func_0205134c(*(u16 *) (arg0 + 0x3A), 0x50, 0xD, func_020524a8(0x792), 1);
        } else {
            ty = tp->list[*(u16 *) (arg0 + 0x36)].type;
            if (ty != 0x3F) {
                if (ty == 0x40) {
                    s = func_020524a8(0x141);
                } else {
                    s = func_020826c8(data_0213df5c + 0x21e4 + ty * 0x2C);
                }
                *(u16 *) (arg0 + 0x3A) = func_0205134c(*(u16 *) (arg0 + 0x3A), 0x50, 0xD, s, 1);
            }
        }
        if (val >= 0xA2D && val <= 0xA35) {
            func_02051a84(func_020524a8(val), buf);
            func_0205161c(*(u16 *) (arg0 + 0x3A), 0xE, 0x28, 0x90, buf, 0);
        } else {
            func_0205161c(*(u16 *) (arg0 + 0x3A), 0xE, 0x28, 0x90, func_020524a8(val), 0);
        }
        *(u16 *) (arg0 + 0x36) = *(u16 *) (arg0 + 0x36) + 1;
        return 0;
    }
    if (arg0[0x3D] != 0) {
        func_02084734(*(s32 *) (data_0213e0a8 + 0xFC), arg0[0x3D]);
    }
    if (arg0[0x3E] != 0) {
        func_02001944(0);
        func_0208474c(*(s32 *) (data_0213e0a8 + 0xFC), arg0[0x3E]);
        func_02001914();
    }
    if (*(u16 *) (arg0 + 0x38) != 0x58) {
        func_02064720(data_0213df5c, *(u16 *) (arg0 + 0x38), 1);
    }
    return 1;
}
