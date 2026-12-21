/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c8cec(const char *fmt, ...);
s32 func_0210566c(void (*cb)(void *), u32 a);
void func_020fbf10(s32);
void func_020c7dd0(void *);

extern s32 data_0214019c;
extern volatile s32 data_02140190;
extern s32 data_021401ac;
extern s32 data_02140184;
extern char data_021368e8[];
extern char data_021353a8[];
extern char *data_02135b84[];
extern char data_02135c6c[];
extern char data_02135c74[];
extern char data_021368d0[];
extern char *data_02135bac[23];
extern char data_02135244[];
extern char data_021368bc[];
extern char data_021368a0[];

static inline void ChangeState(s32 s) {
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = s;
    func_020c8cec(data_02135c74, data_02135b84[data_0214019c]);
}

s32 func_020c7bb4(void) {
    s32 r;
    s32 n;

    func_020c8cec(data_021368e8, data_021353a8, data_0214019c);
    data_02140190 = 10;
    data_021401ac = 0;
    r             = func_0210566c(func_020c7dd0, 0);
    if (r == 0) {
        ChangeState(3);
        return 1;
    }
    if (r != 2) {
        if (data_0214019c == 8) {
            func_020c8cec(data_021368d0);
            ChangeState(3);
            return 1;
        }
        func_020c8cec(data_021368bc, data_021353a8,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    func_020c8cec(data_021368a0);
    ChangeState(3);
    n = data_02140184;
    while (data_02140190 != 11 && data_021401ac == 0 && n > 0) {
        func_020fbf10(0x101d0);
        data_02140190;
        n--;
    }
    return data_021401ac == 0;
}
