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

void func_020c8c24(const char *fmt, ...);
s32 func_02105530(void *cb, u16 aid);
s32 func_02105db0(void *cb, void *recv, u16 recvSize, void *send, u16 sendSize, u16 freq, u16 retry, s32 a, s32 b, s32 c,
                  s32 d);
void func_020c69d8(void *);
extern State data_0214005c;
extern s32 data_0214006c;
extern s32 data_02140050;
extern s32 data_02140058;
extern s32 data_02140064;
extern void *data_02140048;
extern void *data_02140040;
extern Callback data_02140074;
extern u16 data_0214003c;
extern const char *data_02135a44[];
extern const char *data_02135a6c[23];
extern const char data_02135104[];
extern const char data_021354c8[];
extern const char data_02135690[];
extern const char data_02135b2c[];
extern const char data_02135b34[];
extern const char data_02135fec[];
extern const char data_0213600c[];
extern const char data_02136038[];
extern const char data_0213604c[];
extern const char data_02136060[];
extern const char data_02136074[];

static inline const char *ErrStr(s32 e) {
    if (e >= 0 && (u32) e < 0x17) {
        return data_02135a6c[e];
    }
    return data_02135104;
}

static inline void SetErr(s32 e) {
    if (data_0214005c != 9) {
        data_0214006c = e;
    }
}

static inline void SetState(State n) {
    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    data_0214005c = n;
    func_020c8c24(data_02135b34, data_02135a44[data_0214005c]);
}

static inline s32 StartMP(void) {
    s32 r;

    func_020c8c24(data_02136074, data_02135690, data_0214005c);
    data_02140050 = 0x2d;
    if ((u32) (data_0214005c - 4) <= 2) {
        return 1;
    }
    SetState(STATE_4);
    r = func_02105db0(func_020c69d8, data_02140048, data_02140064, data_02140040, data_02140058, 1, 0, 0, 0, 0, 0);
    if (r != 2) {
        func_020c8c24(data_02136060, data_02135690, ErrStr(r));
        SetErr(r);
        return 0;
    }
    return 1;
}

void func_020c6648(Msg *msg) {
    u16 bit = 1 << msg->aid;
    s32 r;

    if (msg->err != 0) {
        func_020c8c24(data_0213604c, data_021354c8, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 7:
            if (data_02140074 != 0 && data_02140074(msg) == 0) {
                r = func_02105530(0, msg->aid);
                if (r != 2) {
                    func_020c8c24(data_02136038, data_021354c8, ErrStr(r));
                    SetErr(r);
                    SetState(STATE_9);
                }
            } else {
                data_0214003c |= bit;
            }
            break;
        case 9:
            func_020c8c24(data_0213600c, msg->aid);
            data_0214003c &= ~bit;
            break;
        case 0:
            if (StartMP() == 0) {
                SetState(STATE_9);
            }
            break;
        case 2:
            break;
        default:
            func_020c8c24(data_02135fec, msg->state);
            break;
    }
    data_02140050 = 0x29;
}
