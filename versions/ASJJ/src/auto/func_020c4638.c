/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 unk_00;
    u16 err;
    u8 unk_04[4];
    u16 type;
    u16 aid;
} ParentEv;

void func_020c87d4();
s32 func_021059d8();
void func_020c4acc(u8 *arg0);

extern s32 data_0213fcc4;
extern s32 data_0213fcd4;
extern s32 data_0213fcb8;
extern s32 data_0213fcc0;
extern s32 data_0213fccc;
extern s32 data_0213fcb0;
extern s32 data_0213fca8;
extern u8 data_0213fc8c;
extern u16 data_0213fc94;
extern u16 data_0213fca4;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern s32 data_021356f4[];
extern u8 data_02134d30[];
extern u8 data_021350ac[];
extern u8 data_021351e4[];
extern u8 data_02135758[];
extern u8 data_02135760[];
extern u8 data_02136080[];
extern u8 data_02136098[];
extern u8 data_021360b4[];
extern u8 data_021360c8[];
extern u8 data_021360e8[];
extern u8 data_02136110[];
extern u8 data_0213613c[];
extern u8 data_0213616c[];
extern u8 data_02136180[];
extern u8 data_02136194[];
extern u8 data_021361a8[];

typedef enum {
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_8 = 8,
    STATE_9 = 9
} State;

static inline void SetState(State state) {
    State next;

    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    next          = state;
    data_0213fcc4 = next;
    func_020c87d4(data_02135760, data_02135670[next]);
}

static inline void SetError(s32 code) {
    if (data_0213fcc4 != 9) {
        data_0213fcd4 = code;
    }
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135698[c] : (s32) data_02134d30;
}

static inline s32 TypeName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_021356f4[c] : (s32) data_02134d30;
}

static inline s32 StartData(void) {
    s32 ret;

    func_020c87d4(data_021361a8, data_021351e4, data_0213fcc4);
    ret =
        func_021059d8(func_020c4acc, data_0213fcb0, (u16) data_0213fccc, data_0213fca8, (u16) data_0213fcc0, 1, 0, 0, 0, 0, 0);
    if (ret != 2) {
        func_020c87d4(data_02136194, data_021351e4, ErrName(ret));
        SetError(ret);
        return 0;
    }
    return 1;
}

void func_020c4638(ParentEv *arg0) {
    func_020c87d4(data_02136180, data_021350ac, data_0213fcc4);
    if (arg0->err != 0) {
        func_020c87d4(data_0213616c, data_021350ac, ErrName(arg0->err));
        SetError(arg0->err);
        if (arg0->err == 0xc) {
            func_020c87d4(data_0213613c);
            SetState(STATE_9);
        } else if (arg0->err == 0xb) {
            func_020c87d4(data_02136110);
            SetState(STATE_9);
        } else if (arg0->err == 1) {
            func_020c87d4(data_021360e8);
            SetState(STATE_9);
        }
        return;
    }
    switch (arg0->type) {
        case 8:
            data_0213fc8c = 1;
            break;
        case 7:
            SetState(STATE_4);
            if (!StartData()) {
                func_020c87d4(data_021360c8);
                SetState(STATE_3);
                return;
            }
            data_0213fc94 = arg0->aid;
            data_0213fca4 |= 1 << arg0->aid;
            data_0213fc8c = 1;
            break;
        case 6:
            if (arg0->err != 0) {
                func_020c87d4(data_021360b4, data_021350ac, ErrName(arg0->err));
                SetError(arg0->err);
            }
            return;
        case 9:
            func_020c87d4(data_02136098);
            SetState(STATE_8);
            data_0213fca4 &= ~(1 << arg0->aid);
            break;
        default:
            func_020c87d4(data_02136080, arg0->type, TypeName(arg0->type));
            break;
    }
    data_0213fcb8 = 0x23;
}
