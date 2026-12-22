/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

void func_020c8c24(const char *fmt, ...);
s32 func_02105530(void (*cb)(void *), u32 a);
void func_020fbdd4(s32);
void func_020c7d08(void *);

extern s32 data_0214005c;
extern volatile s32 data_02140050;
extern s32 data_0214006c;
extern s32 data_02140044;
extern char data_021367a8[];
extern char data_02135268[];
extern char *data_02135a44[];
extern char data_02135b2c[];
extern char data_02135b34[];
extern char data_02136790[];
extern char *data_02135a6c[23];
extern char data_02135104[];
extern char data_0213677c[];
extern char data_02136760[];

static inline void ChangeState(s32 s) {
    func_020c8c24(data_02135b2c, data_02135a44[data_0214005c]);
    data_0214005c = s;
    func_020c8c24(data_02135b34, data_02135a44[data_0214005c]);
}

s32 func_020c7aec(void) {
    s32 r;
    s32 n;

    func_020c8c24(data_021367a8, data_02135268, data_0214005c);
    data_02140050 = 10;
    data_0214006c = 0;
    r             = func_02105530(func_020c7d08, 0);
    if (r == 0) {
        ChangeState(3);
        return 1;
    }
    if (r != 2) {
        if (data_0214005c == 8) {
            func_020c8c24(data_02136790);
            ChangeState(3);
            return 1;
        }
        func_020c8c24(data_0213677c, data_02135268,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    func_020c8c24(data_02136760);
    ChangeState(3);
    n = data_02140044;
    while (data_02140050 != 11 && data_0214006c == 0 && n > 0) {
        func_020fbdd4(0x101d0);
        data_02140050;
        n--;
    }
    return data_0214006c == 0;
}
