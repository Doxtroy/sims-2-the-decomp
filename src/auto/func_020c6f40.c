/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c8cec(const char *fmt, ...);
s32 func_02105844(void (*cb)(void));
void func_020fbf10(u32 t);
void func_020c5b60(void);

extern s32 data_0214019c;
extern const char *data_02135b84[];
extern const char data_02135c6c[];
extern const char data_02135c74[];
extern const char data_021364d8[];
extern const char data_02135344[];
extern s32 data_02140190;
extern s32 data_021401ac;
extern const char *data_02135bac[23];
extern const char data_02135244[];
extern const char data_021364c4[];
extern s32 data_02140184;

static inline void SetState(s32 s) {
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = s;
    func_020c8cec(data_02135c74, data_02135b84[s]);
}

s32 func_020c6f40(void) {
    s32 ret;
    s32 n;

    if (data_0214019c != 2) {
        return 1;
    }
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = 3;
    func_020c8cec(data_02135c74, data_02135b84[data_0214019c]);
    func_020c8cec(data_021364d8, data_02135344, data_0214019c);
    data_02140190 = 0x16;
    data_021401ac = 0;
    ret           = func_02105844(func_020c5b60);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        func_020c8cec(data_021364c4, data_02135344,
                      (ret >= 0 && ret < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[ret]
                                                                                           : data_02135244);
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
