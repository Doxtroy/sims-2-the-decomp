/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c8c24(const char *fmt, ...);
s32 func_02105708(void (*cb)(void));
void func_020fbdd4(u32 t);
void func_020c5a98(void);

extern s32 data_0214005c;
extern const char *data_02135a44[];
extern const char data_02135b2c[];
extern const char data_02135b34[];
extern const char data_02136398[];
extern const char data_02135204[];
extern s32 data_02140050;
extern s32 data_0214006c;
extern const char *data_02135a6c[23];
extern const char data_02135104[];
extern const char data_02136384[];
extern s32 data_02140044;

static inline void SetState(s32 s) {
    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    data_0214005c = s;
    func_020c8c24(data_02135b34, data_02135a44[s]);
}

s32 func_020c6e78(void) {
    s32 ret;
    s32 n;

    if (data_0214005c != 2) {
        return 1;
    }
    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    data_0214005c = 3;
    func_020c8c24(data_02135b34, data_02135a44[data_0214005c]);
    func_020c8c24(data_02136398, data_02135204, data_0214005c);
    data_02140050 = 0x16;
    data_0214006c = 0;
    ret           = func_02105708(func_020c5a98);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        func_020c8c24(data_02136384, data_02135204,
                      (ret >= 0 && ret < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[ret]
                                                                                           : data_02135104);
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
