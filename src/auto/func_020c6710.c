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

void func_020c8cec(const char *fmt, ...);
s32 func_0210566c(void *cb, u16 aid);
s32 func_02105eec(void *cb, void *recv, u16 recvSize, void *send, u16 sendSize, u16 freq, u16 retry, s32 a, s32 b, s32 c,
                  s32 d);
void func_020c6aa0(void *);
extern State data_0214019c;
extern s32 data_021401ac;
extern s32 data_02140190;
extern s32 data_02140198;
extern s32 data_021401a4;
extern void *data_02140188;
extern void *data_02140180;
extern Callback data_021401b4;
extern u16 data_0214017c;
extern const char *data_02135b84[];
extern const char *data_02135bac[23];
extern const char data_02135244[];
extern const char data_02135608[];
extern const char data_021357d0[];
extern const char data_02135c6c[];
extern const char data_02135c74[];
extern const char data_0213612c[];
extern const char data_0213614c[];
extern const char data_02136178[];
extern const char data_0213618c[];
extern const char data_021361a0[];
extern const char data_021361b4[];

static inline const char *ErrStr(s32 e) {
    if (e >= 0 && (u32) e < 0x17) {
        return data_02135bac[e];
    }
    return data_02135244;
}

static inline void SetErr(s32 e) {
    if (data_0214019c != 9) {
        data_021401ac = e;
    }
}

static inline void SetState(State n) {
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = n;
    func_020c8cec(data_02135c74, data_02135b84[data_0214019c]);
}

static inline s32 StartMP(void) {
    s32 r;

    func_020c8cec(data_021361b4, data_021357d0, data_0214019c);
    data_02140190 = 0x2d;
    if ((u32) (data_0214019c - 4) <= 2) {
        return 1;
    }
    SetState(STATE_4);
    r = func_02105eec(func_020c6aa0, data_02140188, data_021401a4, data_02140180, data_02140198, 1, 0, 0, 0, 0, 0);
    if (r != 2) {
        func_020c8cec(data_021361a0, data_021357d0, ErrStr(r));
        SetErr(r);
        return 0;
    }
    return 1;
}

void func_020c6710(Msg *msg) {
    u16 bit = 1 << msg->aid;
    s32 r;

    if (msg->err != 0) {
        func_020c8cec(data_0213618c, data_02135608, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 7:
            if (data_021401b4 != 0 && data_021401b4(msg) == 0) {
                r = func_0210566c(0, msg->aid);
                if (r != 2) {
                    func_020c8cec(data_02136178, data_02135608, ErrStr(r));
                    SetErr(r);
                    SetState(STATE_9);
                }
            } else {
                data_0214017c |= bit;
            }
            break;
        case 9:
            func_020c8cec(data_0213614c, msg->aid);
            data_0214017c &= ~bit;
            break;
        case 0:
            if (StartMP() == 0) {
                SetState(STATE_9);
            }
            break;
        case 2:
            break;
        default:
            func_020c8cec(data_0213612c, msg->state);
            break;
    }
    data_02140190 = 0x29;
}
