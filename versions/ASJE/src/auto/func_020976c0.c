/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Edit {
    s32 unk_00;
    u8 *unk_04;
    s32 len;
    s32 pos;
    u8 buf[1];
} Edit;

typedef struct Msg {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    void *unk_10;
    s32 unk_14;
    s32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
    s32 unk_38;
    s32 unk_3C;
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
} Msg;

void func_02048090(s32, s32, s32, s32, s32, s32);
void *func_0202693c(void *);
void func_020117e8(void *, s32, Msg *, void *);
void func_02018acc(void *);
extern s32 data_02139e64;
extern u8 *data_0213e2f4;
extern u8 *data_0213e440;

static inline void addMoney(s32 amt) {
    u8 *g = data_0213e2f4;
    u8 *e = g + 0x2f60;
    s32 t;
    *(s32 *) (g + 0x2000 + 0xf60) = *(s32 *) (g + 0x2000 + 0xf60) + amt;
    t                             = *(s32 *) (g + 0x2000 + 0xf60);
    if (t > 0xf423f) {
        *(s32 *) e = 0xf423f;
    } else if (t < 0) {
        *(s32 *) e = 0;
    }
    e[0xc]           = 1;
    *(s32 *) (e + 4) = *(s32 *) (e + 4) + amt;
    t                = *(s32 *) (e + 4);
    if (t > 0xf423f || t < 0) {
        *(s32 *) (e + 4) = 0xf423f;
    }
}

static inline void insertChar(Edit *ed, u8 c) {
    s32 i;
    for (i = ed->len; i > ed->pos; i--) {
        ed->buf[i] = ed->buf[(u32) (i - 1)];
    }
    ed->buf[ed->pos] = c;
    ed->pos++;
    ed->len++;
}

s32 func_020976c0(Edit *ed, s32 idx) {
    Msg msg;
    u8 *other;

    switch (ed->buf[idx]) {
        case 0x2b:
            func_02048090(data_02139e64, 0x25, 1, *(u16 *) (ed->unk_04 + 0xa), 0, 0);
            break;
        case 0x2c:
            func_0202693c(&msg);
            other      = *(u8 **) (data_0213e440 + 0xf8);
            msg.unk_1C = 0;
            msg.unk_2C = 0;
            msg.unk_10 = other;
            func_020117e8(ed->unk_04, 8, &msg, 0);
            msg.unk_1C = 0;
            msg.unk_2C = 0;
            msg.unk_10 = ed->unk_04;
            func_020117e8(other, 8, &msg, 0);
            func_02048090(data_02139e64, 0x20, 1, (s32) other, (s32) ed->unk_04, 0);
            func_02018acc(&msg);
            break;
        case 0x42:
            addMoney(0x5dc);
            data_0213e2f4[0x27] -= 10;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x27] >= 10) {
                insertChar(ed, 0x42);
            }
            if (data_0213e2f4[0x27] >= 1) {
                insertChar(ed, 0x41);
            }
            return 4;
        case 0x41:
            addMoney(0x96);
            data_0213e2f4[0x27] -= 1;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x27] >= 10) {
                insertChar(ed, 0x42);
            }
            if (data_0213e2f4[0x27] >= 1) {
                insertChar(ed, 0x41);
            }
            return 4;
        case 0x44:
            addMoney(0xc8);
            data_0213e2f4[0x26] -= 10;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x26] >= 10) {
                insertChar(ed, 0x44);
            }
            if (data_0213e2f4[0x26] >= 1) {
                insertChar(ed, 0x43);
            }
            return 4;
        case 0x43:
            addMoney(0x14);
            data_0213e2f4[0x26] -= 1;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x26] >= 10) {
                insertChar(ed, 0x44);
            }
            if (data_0213e2f4[0x26] >= 1) {
                insertChar(ed, 0x43);
            }
            return 4;
        case 0x46:
            addMoney(0x190);
            data_0213e2f4[0x24] -= 10;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x24] >= 10) {
                insertChar(ed, 0x46);
            }
            if (data_0213e2f4[0x24] >= 1) {
                insertChar(ed, 0x45);
            }
            return 4;
        case 0x45:
            addMoney(0x28);
            data_0213e2f4[0x24] -= 1;
            ed->len = 0;
            ed->pos = 0;
            if (*(u16 *) (ed->unk_04 + 0xa) == 0x2c) {
                insertChar(ed, 0x2c);
            } else {
                insertChar(ed, 0x2b);
            }
            if (data_0213e2f4[0x24] >= 10) {
                insertChar(ed, 0x46);
            }
            if (data_0213e2f4[0x24] >= 1) {
                insertChar(ed, 0x45);
            }
            return 4;
    }
    return 2;
}
