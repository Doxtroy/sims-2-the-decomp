/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Msg {
    u16 api;
    u16 err;
    u16 state;
} Msg;

typedef enum State {
    STATE_0,
    STATE_4 = 4,
    STATE_5,
    STATE_6,
    STATE_9 = 9
} State;

void func_020c8cec(const char *fmt, ...);
s32 func_02106b78(void *info, u16 port, u16 aidBitmap, u16 dataLength, s32 doubleMode);
s32 func_02106ec0(void *buf, void *cb);
void func_020c6e40(u8 *);
extern State data_0214019c;
extern s32 data_021401ac;
extern s32 data_021401a8;
extern s32 data_02140190;
extern u8 data_02140160;
extern u8 data_02140240[];
extern u8 data_021405a0[];
extern const char *data_02135b84[];
extern const char *data_02135bac[23];
extern const char data_02135244[];
extern const char data_021358e4[];
extern const char data_02135b44[];
extern const char data_02135c6c[];
extern const char data_02135c74[];
extern const char data_021361c8[];
extern const char data_021361e8[];
extern const char data_02136200[];
extern const char data_02136214[];
extern const char data_02136228[];
extern const char data_0213623c[];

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

static inline s32 StartKeyShare(void) {
    s32 r;

    func_020c8cec(data_0213623c, data_02135b44, data_0214019c);
    data_02140190 = 0x2a;
    SetState(STATE_6);
    r = func_02106ec0(func_020c6e40, data_02140240);
    if (r != 2) {
        func_020c8cec(data_02136228, data_02135b44, ErrStr(r));
        SetErr(r);
        SetState(STATE_9);
        return 0;
    }
    return 1;
}

void func_020c6aa0(Msg *msg) {
    s32 r;

    if (msg->err != 0) {
        func_020c8cec(data_02136214, data_021358e4, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 10:
            if (data_021401a8 == 2) {
                if (data_0214019c == 4) {
                    if (StartKeyShare() == 0) {
                        SetState(STATE_9);
                    }
                    return;
                }
                if (data_0214019c == 6) {
                    return;
                }
            } else if (data_021401a8 == 4) {
                r = func_02106b78(data_021405a0, 0xd, 0xf, 0x7c, data_02140160);
                if (r != 0) {
                    func_020c8cec(data_02136200, data_021358e4, ErrStr(r));
                    SetErr(r);
                    SetState(STATE_9);
                    return;
                }
                func_020c8cec(data_021361e8);
                SetState(STATE_5);
            } else {
                SetState(STATE_4);
            }
            break;
        case 11:
            break;
        case 12:
            break;
        case 13:
            break;
        default:
            func_020c8cec(data_021361c8, msg->state);
            break;
    }
    data_02140190 = 0x2d;
}
