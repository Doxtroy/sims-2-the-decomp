/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void func_020c8c24(const char *fmt, ...);
extern s32 func_02105b30(void *cb);
extern void func_020fbdd4(u32 n);
extern void func_020c8984(void);

extern s32 data_0214005c;
extern char data_02135e60[];
extern char data_02135178[];
extern volatile s32 data_02140050;
extern u8 data_02140024;
extern volatile s32 data_0214006c;
extern char data_02135e48[];
extern char *data_02135a6c[23];
extern char data_02135104[];
extern char data_02135e34[];
extern char data_02135e18[];
extern s32 data_02140044;

s32 func_020c8824(void) {
    s32 r;
    s32 n;
    func_020c8c24(data_02135e60, data_02135178, data_0214005c);
    data_02140050 = 0x2f;
    data_02140024 = 0;
    data_0214006c = 0;
    r             = func_02105b30(func_020c8984);
    if (r == 0) {
        func_020c8c24(data_02135e48);
        return 1;
    }
    if (r != 2) {
        func_020c8c24(data_02135e34, data_02135178,
                      (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r] : data_02135104);
        if (data_0214005c != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    func_020c8c24(data_02135e18);
    n = data_02140044;
    while (data_02140050 != 0x30 && data_0214006c == 0 && n > 0) {
        func_020fbdd4(0x101d0);
        data_02140050;
        n--;
    }
    return data_0214006c == 0;
}
