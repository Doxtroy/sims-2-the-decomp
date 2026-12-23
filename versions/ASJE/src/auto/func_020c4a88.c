/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 unk_00;
    u16 err;
    u8 unk_04[4];
    u16 type;
    u16 aid;
} ParentEv;

void func_020c8c24();
s32 func_02105db0();
void func_020c4f1c(u8 *arg0);

extern s32 data_0214005c;
extern s32 data_0214006c;
extern s32 data_02140050;
extern s32 data_02140058;
extern s32 data_02140064;
extern s32 data_02140048;
extern s32 data_02140040;
extern u8 data_02140024;
extern u16 data_0214002c;
extern u16 data_0214003c;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern s32 data_02135ac8[];
extern u8 data_02135104[];
extern u8 data_02135480[];
extern u8 data_021355b8[];
extern u8 data_02135b2c[];
extern u8 data_02135b34[];
extern u8 data_02136454[];
extern u8 data_0213646c[];
extern u8 data_02136488[];
extern u8 data_0213649c[];
extern u8 data_021364bc[];
extern u8 data_021364e4[];
extern u8 data_02136510[];
extern u8 data_02136540[];
extern u8 data_02136554[];
extern u8 data_02136568[];
extern u8 data_0213657c[];

typedef enum {
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_8 = 8,
    STATE_9 = 9
} State;

static inline void SetState(State state) {
    State next;

    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    next          = state;
    data_0214005c = next;
    func_020c8c24(data_02135b34, data_02135a44[next]);
}

static inline void SetError(s32 code) {
    if (data_0214005c != 9) {
        data_0214006c = code;
    }
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135a6c[c] : (s32) data_02135104;
}

static inline s32 TypeName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135ac8[c] : (s32) data_02135104;
}

static inline s32 StartData(void) {
    s32 ret;

    func_020c8c24(data_0213657c, data_021355b8, data_0214005c);
    ret =
        func_02105db0(func_020c4f1c, data_02140048, (u16) data_02140064, data_02140040, (u16) data_02140058, 1, 0, 0, 0, 0, 0);
    if (ret != 2) {
        func_020c8c24(data_02136568, data_021355b8, ErrName(ret));
        SetError(ret);
        return 0;
    }
    return 1;
}

void func_020c4a88(ParentEv *arg0) {
    func_020c8c24(data_02136554, data_02135480, data_0214005c);
    if (arg0->err != 0) {
        func_020c8c24(data_02136540, data_02135480, ErrName(arg0->err));
        SetError(arg0->err);
        if (arg0->err == 0xc) {
            func_020c8c24(data_02136510);
            SetState(STATE_9);
        } else if (arg0->err == 0xb) {
            func_020c8c24(data_021364e4);
            SetState(STATE_9);
        } else if (arg0->err == 1) {
            func_020c8c24(data_021364bc);
            SetState(STATE_9);
        }
        return;
    }
    switch (arg0->type) {
        case 8:
            data_02140024 = 1;
            break;
        case 7:
            SetState(STATE_4);
            if (!StartData()) {
                func_020c8c24(data_0213649c);
                SetState(STATE_3);
                return;
            }
            data_0214002c = arg0->aid;
            data_0214003c |= 1 << arg0->aid;
            data_02140024 = 1;
            break;
        case 6:
            if (arg0->err != 0) {
                func_020c8c24(data_02136488, data_02135480, ErrName(arg0->err));
                SetError(arg0->err);
            }
            return;
        case 9:
            func_020c8c24(data_0213646c);
            SetState(STATE_8);
            data_0214003c &= ~(1 << arg0->aid);
            break;
        default:
            func_020c8c24(data_02136454, arg0->type, TypeName(arg0->type));
            break;
    }
    data_02140050 = 0x23;
}
