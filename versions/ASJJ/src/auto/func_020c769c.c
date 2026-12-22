/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c87d4(const char *fmt, ...);
s32 func_02105158(void (*cb)(void *), u32 a);
void func_020fb9fc(s32);
void func_020c78b8(void *);

extern s32 data_0213fcc4;
extern volatile s32 data_0213fcb8;
extern s32 data_0213fcd4;
extern s32 data_0213fcac;
extern char data_021363d4[];
extern char data_02134e94[];
extern char *data_02135670[];
extern char data_02135758[];
extern char data_02135760[];
extern char data_021363bc[];
extern char *data_02135698[23];
extern char data_02134d30[];
extern char data_021363a8[];
extern char data_0213638c[];

static inline void ChangeState(s32 s) {
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = s;
    func_020c87d4(data_02135760, data_02135670[data_0213fcc4]);
}

s32 func_020c769c(void) {
    s32 r;
    s32 n;

    func_020c87d4(data_021363d4, data_02134e94, data_0213fcc4);
    data_0213fcb8 = 10;
    data_0213fcd4 = 0;
    r             = func_02105158(func_020c78b8, 0);
    if (r == 0) {
        ChangeState(3);
        return 1;
    }
    if (r != 2) {
        if (data_0213fcc4 == 8) {
            func_020c87d4(data_021363bc);
            ChangeState(3);
            return 1;
        }
        func_020c87d4(data_021363a8, data_02134e94,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    func_020c87d4(data_0213638c);
    ChangeState(3);
    n = data_0213fcac;
    while (data_0213fcb8 != 11 && data_0213fcd4 == 0 && n > 0) {
        func_020fb9fc(0x101d0);
        data_0213fcb8;
        n--;
    }
    return data_0213fcd4 == 0;
}
