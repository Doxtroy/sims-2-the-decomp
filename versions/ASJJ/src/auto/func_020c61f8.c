/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Msg {
    u16 api;
    u16 err;
    u8 pad4[4];
    u16 state;
    u8 padA[6];
    u16 aid;
} Msg;

typedef s32 (*Callback)(Msg *);

typedef enum State {
    STATE_0,
    STATE_4 = 4,
    STATE_5,
    STATE_6,
    STATE_9 = 9
} State;

void func_020c87d4(const char *fmt, ...);
s32 func_02105158(void *cb, u16 aid);
s32 func_021059d8(void *cb, void *recv, u16 recvSize, void *send, u16 sendSize, u16 freq, u16 retry, s32 a, s32 b, s32 c,
                  s32 d);
void func_020c6588(void *);
extern State data_0213fcc4;
extern s32 data_0213fcd4;
extern s32 data_0213fcb8;
extern s32 data_0213fcc0;
extern s32 data_0213fccc;
extern void *data_0213fcb0;
extern void *data_0213fca8;
extern Callback data_0213fcdc;
extern u16 data_0213fca4;
extern const char *data_02135670[];
extern const char *data_02135698[23];
extern const char data_02134d30[];
extern const char data_021350f4[];
extern const char data_021352bc[];
extern const char data_02135758[];
extern const char data_02135760[];
extern const char data_02135c18[];
extern const char data_02135c38[];
extern const char data_02135c64[];
extern const char data_02135c78[];
extern const char data_02135c8c[];
extern const char data_02135ca0[];

static inline const char *ErrStr(s32 e) {
    if (e >= 0 && (u32) e < 0x17) {
        return data_02135698[e];
    }
    return data_02134d30;
}

static inline void SetErr(s32 e) {
    if (data_0213fcc4 != 9) {
        data_0213fcd4 = e;
    }
}

static inline void SetState(State n) {
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = n;
    func_020c87d4(data_02135760, data_02135670[data_0213fcc4]);
}

static inline s32 StartMP(void) {
    s32 r;

    func_020c87d4(data_02135ca0, data_021352bc, data_0213fcc4);
    data_0213fcb8 = 0x2d;
    if ((u32) (data_0213fcc4 - 4) <= 2) {
        return 1;
    }
    SetState(STATE_4);
    r = func_021059d8(func_020c6588, data_0213fcb0, data_0213fccc, data_0213fca8, data_0213fcc0, 1, 0, 0, 0, 0, 0);
    if (r != 2) {
        func_020c87d4(data_02135c8c, data_021352bc, ErrStr(r));
        SetErr(r);
        return 0;
    }
    return 1;
}

void func_020c61f8(Msg *msg) {
    u16 bit = 1 << msg->aid;
    s32 r;

    if (msg->err != 0) {
        func_020c87d4(data_02135c78, data_021350f4, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 7:
            if (data_0213fcdc != 0 && data_0213fcdc(msg) == 0) {
                r = func_02105158(0, msg->aid);
                if (r != 2) {
                    func_020c87d4(data_02135c64, data_021350f4, ErrStr(r));
                    SetErr(r);
                    SetState(STATE_9);
                }
            } else {
                data_0213fca4 |= bit;
            }
            break;
        case 9:
            func_020c87d4(data_02135c38, msg->aid);
            data_0213fca4 &= ~bit;
            break;
        case 0:
            if (StartMP() == 0) {
                SetState(STATE_9);
            }
            break;
        case 2:
            break;
        default:
            func_020c87d4(data_02135c18, msg->state);
            break;
    }
    data_0213fcb8 = 0x29;
}
