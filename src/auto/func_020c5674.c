/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef enum {
    K9 = 9
} E9;

typedef struct {
    s32 p;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} Q;

typedef struct {
    u16 unk_00;
    u16 err;
    u16 unk_04;
    u16 unk_06;
    u16 type;
    u8 mac[6];
    u8 unk_10[0x26];
    u16 unk_36;
    u8 unk_38[4];
    s32 unk_3c;
    u8 unk_40[3];
    u8 flags;
} Ev;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} D200;

void func_020c8cec();
s32 func_02105474(void);
u16 func_02105284(void);
s32 func_0210588c();
s32 func_02105844();
void func_020fbf10(u32 t);
void func_020fae5c(void *p, s32 n);
void func_020c5b60(void);
void func_020c5674(Ev *arg0);

extern s32 data_0214019c;
extern s32 data_02135b84[];
extern u8 data_02135c6c[];
extern u8 data_02135c74[];
extern u16 data_02140170;
extern void (*data_021401a0)(void *);
extern Q data_021401e0;
extern u16 data_02140174;
extern u8 data_02136414[];
extern u8 data_02135434[];
extern s32 data_02135bac[];
extern u8 data_02136400[];
extern s32 data_021401ac;
extern u8 data_021363ec[];
extern u8 data_021402e0[];
extern u8 data_02135244[];
extern u8 data_021363d8[];
extern u8 data_021364b0[];
extern u8 data_02135500[];
extern u8 data_0213649c[];
extern u8 data_02136464[];
extern D200 data_02140200;
extern u8 data_0213644c[];
extern u8 data_02136438[];
extern u8 data_02136428[];
extern u8 data_021364d8[];
extern u8 data_02135344[];
extern s32 data_02140190;
extern u8 data_021364c4[];
extern s32 data_02140184;

static inline void SetState9(void) {
    E9 k9;

    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c], data_0214019c);
    k9            = K9;
    data_0214019c = k9;
    func_020c8cec(data_02135c74, data_02135b84[k9], &data_0214019c);
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135bac[c] : (s32) data_02135244;
}

static inline s32 Join(void) {
    s32 ret;
    s32 n;

    func_020c8cec(data_021364d8, data_02135344, data_0214019c);
    data_02140190 = 0x16;
    data_021401ac = 0;
    ret           = func_02105844(func_020c5b60);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        func_020c8cec(data_021364c4, data_02135344, (ret >= 0 && (u32) ret < 0x17) ? data_02135bac[ret] : (s32) data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = ret;
        }
        return 0;
    }
    n = data_02140184;
    while (data_02140190 != 0x17 && data_021401ac == 0 && n > 0) {
        func_020fbf10(0x101D0);
        *(volatile s32 *) &data_02140190;
        n--;
    }
    return data_021401ac == 0;
}

static inline s32 Scan(void) {
    s32 r4;
    u32 r3;
    s32 r2;
    s32 ret;
    s32 res;
    u16 r1h;

    func_020c8cec(data_02136414, data_02135434, data_0214019c);

    res = func_02105474();
    if (res == 0x8000) {
        func_020c8cec(data_02136400, data_02135434, data_02135bac[3]);
        if (data_0214019c != 9) {
            data_021401ac = 3;
        }
        ret = 0;
    } else if (res == 0) {
        func_020c8cec(data_021363ec, data_02135434, data_02135bac[0x58 / 4]);
        if (data_0214019c != 9) {
            data_021401ac = 0x16;
        }
        ret = 0;
    } else {
        r1h = data_02140170;
        if (r1h == 0) {
            r3 = data_021401e0.f4;
            do {
                r3 = (u16) (r3 + 1);
                if (r3 > 0x10) {
                    r3 = 1;
                }
            } while ((res & (1 << (r3 - 1))) == 0);
            data_021401e0.f4 = r3;
        } else {
            data_021401e0.f4 = r1h;
        }
        data_021401e0.f6 = func_02105284();
        data_021401e0.p  = (s32) data_021402e0;
        r4               = func_0210588c(func_020c5674, &data_021401e0);
        if (r4 != 2) {
            if (r4 >= 0 && (u32) r4 < 0x17) {
                r2 = data_02135bac[r4];
            } else {
                r2 = (s32) data_02135244;
            }
            func_020c8cec(data_021363d8, data_02135434, r2);
            if (data_0214019c != 9) {
                data_021401ac = r4;
            }
            ret = 0;
        } else {
            ret = 1;
        }
    }
    return ret;
}

void func_020c5674(Ev *arg0) {
    func_020c8cec(data_021364b0, data_02135500, data_0214019c);
    if (arg0->err != 0) {
        func_020c8cec(data_0213649c, data_02135500, ErrName(arg0->err));
        {
            s32 code = arg0->err;
            s32 s    = data_0214019c;
            E9 k9;
            if (s != 9) {
                data_021401ac = code;
            }
            func_020c8cec(data_02135c6c, data_02135b84[s], s);
            k9            = K9;
            data_0214019c = k9;
            func_020c8cec(data_02135c74, data_02135b84[k9], &data_0214019c);
        }
        return;
    }
    if (data_0214019c != 2) {
        return;
    }
    switch (arg0->type) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            func_020c8cec(data_02136464, arg0->mac[0], arg0->mac[1], arg0->mac[2], arg0->mac[3], arg0->mac[4], arg0->mac[5]);
            if (arg0->unk_36 < 8 || arg0->unk_3c != data_02140200.unk_08) {
                func_020c8cec(data_0213644c);
                break;
            }
            if ((arg0->flags & 1) == 0) {
                func_020c8cec(data_02136438);
                break;
            }
            func_020c8cec(data_02136428);
            func_020fae5c(data_021402e0, 0xc0);
            if (data_021401a0 != 0) {
                data_021401a0(data_021402e0);
            }
            if (data_02140174 != 0) {
                if (Join() != 0) {
                    return;
                }
                SetState9();
                return;
            }
            break;
    }
    if (Scan() != 0) {
        return;
    }
    SetState9();
}
