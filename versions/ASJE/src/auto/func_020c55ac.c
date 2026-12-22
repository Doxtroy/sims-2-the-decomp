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

void func_020c8c24();
s32 func_02105338(void);
u16 func_02105148(void);
s32 func_02105750();
s32 func_02105708();
void func_020fbdd4(u32 t);
void func_020fad20(void *p, s32 n);
void func_020c5a98(void);
void func_020c55ac(Ev *arg0);

extern s32 data_0214005c;
extern s32 data_02135a44[];
extern u8 data_02135b2c[];
extern u8 data_02135b34[];
extern u16 data_02140030;
extern void (*data_02140060)(void *);
extern Q data_021400a0;
extern u16 data_02140034;
extern u8 data_021362d4[];
extern u8 data_021352f4[];
extern s32 data_02135a6c[];
extern u8 data_021362c0[];
extern s32 data_0214006c;
extern u8 data_021362ac[];
extern u8 data_021401a0[];
extern u8 data_02135104[];
extern u8 data_02136298[];
extern u8 data_02136370[];
extern u8 data_021353c0[];
extern u8 data_0213635c[];
extern u8 data_02136324[];
extern D200 data_021400c0;
extern u8 data_0213630c[];
extern u8 data_021362f8[];
extern u8 data_021362e8[];
extern u8 data_02136398[];
extern u8 data_02135204[];
extern s32 data_02140050;
extern u8 data_02136384[];
extern s32 data_02140044;

static inline void SetState9(void) {
    E9 k9;

    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c], data_0214005c);
    k9            = K9;
    data_0214005c = k9;
    func_020c8c24(data_02135b34, data_02135a44[k9], &data_0214005c);
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135a6c[c] : (s32) data_02135104;
}

static inline s32 Join(void) {
    s32 ret;
    s32 n;

    func_020c8c24(data_02136398, data_02135204, data_0214005c);
    data_02140050 = 0x16;
    data_0214006c = 0;
    ret           = func_02105708(func_020c5a98);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        func_020c8c24(data_02136384, data_02135204, (ret >= 0 && (u32) ret < 0x17) ? data_02135a6c[ret] : (s32) data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = ret;
        }
        return 0;
    }
    n = data_02140044;
    while (data_02140050 != 0x17 && data_0214006c == 0 && n > 0) {
        func_020fbdd4(0x101D0);
        *(volatile s32 *) &data_02140050;
        n--;
    }
    return data_0214006c == 0;
}

static inline s32 Scan(void) {
    s32 r4;
    u32 r3;
    s32 r2;
    s32 ret;
    s32 res;
    u16 r1h;

    func_020c8c24(data_021362d4, data_021352f4, data_0214005c);

    res = func_02105338();
    if (res == 0x8000) {
        func_020c8c24(data_021362c0, data_021352f4, data_02135a6c[3]);
        if (data_0214005c != 9) {
            data_0214006c = 3;
        }
        ret = 0;
    } else if (res == 0) {
        func_020c8c24(data_021362ac, data_021352f4, data_02135a6c[0x58 / 4]);
        if (data_0214005c != 9) {
            data_0214006c = 0x16;
        }
        ret = 0;
    } else {
        r1h = data_02140030;
        if (r1h == 0) {
            r3 = data_021400a0.f4;
            do {
                r3 = (u16) (r3 + 1);
                if (r3 > 0x10) {
                    r3 = 1;
                }
            } while ((res & (1 << (r3 - 1))) == 0);
            data_021400a0.f4 = r3;
        } else {
            data_021400a0.f4 = r1h;
        }
        data_021400a0.f6 = func_02105148();
        data_021400a0.p  = (s32) data_021401a0;
        r4               = func_02105750(func_020c55ac, &data_021400a0);
        if (r4 != 2) {
            if (r4 >= 0 && (u32) r4 < 0x17) {
                r2 = data_02135a6c[r4];
            } else {
                r2 = (s32) data_02135104;
            }
            func_020c8c24(data_02136298, data_021352f4, r2);
            if (data_0214005c != 9) {
                data_0214006c = r4;
            }
            ret = 0;
        } else {
            ret = 1;
        }
    }
    return ret;
}

void func_020c55ac(Ev *arg0) {
    func_020c8c24(data_02136370, data_021353c0, data_0214005c);
    if (arg0->err != 0) {
        func_020c8c24(data_0213635c, data_021353c0, ErrName(arg0->err));
        {
            s32 code = arg0->err;
            s32 s    = data_0214005c;
            E9 k9;
            if (s != 9) {
                data_0214006c = code;
            }
            func_020c8c24(data_02135b2c, data_02135a44[s], s);
            k9            = K9;
            data_0214005c = k9;
            func_020c8c24(data_02135b34, data_02135a44[k9], &data_0214005c);
        }
        return;
    }
    if (data_0214005c != 2) {
        return;
    }
    switch (arg0->type) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            func_020c8c24(data_02136324, arg0->mac[0], arg0->mac[1], arg0->mac[2], arg0->mac[3], arg0->mac[4], arg0->mac[5]);
            if (arg0->unk_36 < 8 || arg0->unk_3c != data_021400c0.unk_08) {
                func_020c8c24(data_0213630c);
                break;
            }
            if ((arg0->flags & 1) == 0) {
                func_020c8c24(data_021362f8);
                break;
            }
            func_020c8c24(data_021362e8);
            func_020fad20(data_021401a0, 0xc0);
            if (data_02140060 != 0) {
                data_02140060(data_021401a0);
            }
            if (data_02140034 != 0) {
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
