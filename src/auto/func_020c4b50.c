/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 unk_00;
    u16 err;
    u8 unk_04[4];
    u16 type;
    u16 aid;
} ParentEv;

void func_020c8cec();
s32 func_02105eec();
void func_020c4fe4(u8 *arg0);

extern s32 data_0214019c;
extern s32 data_021401ac;
extern s32 data_02140190;
extern s32 data_02140198;
extern s32 data_021401a4;
extern s32 data_02140188;
extern s32 data_02140180;
extern u8 data_02140164;
extern u16 data_0214016c;
extern u16 data_0214017c;
extern s32 data_02135b84[];
extern s32 data_02135bac[];
extern s32 data_02135c08[];
extern u8 data_02135244[];
extern u8 data_021355c0[];
extern u8 data_021356f8[];
extern u8 data_02135c6c[];
extern u8 data_02135c74[];
extern u8 data_02136594[];
extern u8 data_021365ac[];
extern u8 data_021365c8[];
extern u8 data_021365dc[];
extern u8 data_021365fc[];
extern u8 data_02136624[];
extern u8 data_02136650[];
extern u8 data_02136680[];
extern u8 data_02136694[];
extern u8 data_021366a8[];
extern u8 data_021366bc[];

typedef enum {
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_8 = 8,
    STATE_9 = 9
} State;

static inline void SetState(State state) {
    State next;

    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    next          = state;
    data_0214019c = next;
    func_020c8cec(data_02135c74, data_02135b84[next]);
}

static inline void SetError(s32 code) {
    if (data_0214019c != 9) {
        data_021401ac = code;
    }
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135bac[c] : (s32) data_02135244;
}

static inline s32 TypeName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135c08[c] : (s32) data_02135244;
}

static inline s32 StartData(void) {
    s32 ret;

    func_020c8cec(data_021366bc, data_021356f8, data_0214019c);
    ret =
        func_02105eec(func_020c4fe4, data_02140188, (u16) data_021401a4, data_02140180, (u16) data_02140198, 1, 0, 0, 0, 0, 0);
    if (ret != 2) {
        func_020c8cec(data_021366a8, data_021356f8, ErrName(ret));
        SetError(ret);
        return 0;
    }
    return 1;
}

void func_020c4b50(ParentEv *arg0) {
    func_020c8cec(data_02136694, data_021355c0, data_0214019c);
    if (arg0->err != 0) {
        func_020c8cec(data_02136680, data_021355c0, ErrName(arg0->err));
        SetError(arg0->err);
        if (arg0->err == 0xc) {
            func_020c8cec(data_02136650);
            SetState(STATE_9);
        } else if (arg0->err == 0xb) {
            func_020c8cec(data_02136624);
            SetState(STATE_9);
        } else if (arg0->err == 1) {
            func_020c8cec(data_021365fc);
            SetState(STATE_9);
        }
        return;
    }
    switch (arg0->type) {
        case 8:
            data_02140164 = 1;
            break;
        case 7:
            SetState(STATE_4);
            if (!StartData()) {
                func_020c8cec(data_021365dc);
                SetState(STATE_3);
                return;
            }
            data_0214016c = arg0->aid;
            data_0214017c |= 1 << arg0->aid;
            data_02140164 = 1;
            break;
        case 6:
            if (arg0->err != 0) {
                func_020c8cec(data_021365c8, data_021355c0, ErrName(arg0->err));
                SetError(arg0->err);
            }
            return;
        case 9:
            func_020c8cec(data_021365ac);
            SetState(STATE_8);
            data_0214017c &= ~(1 << arg0->aid);
            break;
        default:
            func_020c8cec(data_02136594, arg0->type, TypeName(arg0->type));
            break;
    }
    data_02140190 = 0x23;
}
