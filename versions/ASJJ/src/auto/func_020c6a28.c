/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c87d4(const char *fmt, ...);
s32 func_02105330(void (*cb)(void));
void func_020fb9fc(u32 t);
void func_020c5648(void);

extern s32 data_0213fcc4;
extern const char *data_02135670[];
extern const char data_02135758[];
extern const char data_02135760[];
extern const char data_02135fc4[];
extern const char data_02134e30[];
extern s32 data_0213fcb8;
extern s32 data_0213fcd4;
extern const char *data_02135698[23];
extern const char data_02134d30[];
extern const char data_02135fb0[];
extern s32 data_0213fcac;

static inline void SetState(s32 s) {
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = s;
    func_020c87d4(data_02135760, data_02135670[s]);
}

s32 func_020c6a28(void) {
    s32 ret;
    s32 n;

    if (data_0213fcc4 != 2) {
        return 1;
    }
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = 3;
    func_020c87d4(data_02135760, data_02135670[data_0213fcc4]);
    func_020c87d4(data_02135fc4, data_02134e30, data_0213fcc4);
    data_0213fcb8 = 0x16;
    data_0213fcd4 = 0;
    ret           = func_02105330(func_020c5648);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        func_020c87d4(data_02135fb0, data_02134e30,
                      (ret >= 0 && ret < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[ret]
                                                                                           : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = ret;
        }
        return 0;
    }
    n = data_0213fcac;
    while (data_0213fcb8 != 0x17 && data_0213fcd4 == 0 && n > 0) {
        func_020fb9fc(0x101D0);
        *(volatile s32 *) &data_0213fcb8;
        n--;
    }
    return data_0213fcd4 == 0;
}
