/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void func_020c8cec(const char *fmt, ...);
extern s32 func_02105c6c(void *cb);
extern void func_020fbf10(u32 n);
extern void func_020c8a4c(void);

extern s32 data_0214019c;
extern char data_02135fa0[];
extern char data_021352b8[];
extern volatile s32 data_02140190;
extern u8 data_02140164;
extern volatile s32 data_021401ac;
extern char data_02135f88[];
extern char *data_02135bac[23];
extern char data_02135244[];
extern char data_02135f74[];
extern char data_02135f58[];
extern s32 data_02140184;

s32 func_020c88ec(void) {
    s32 r;
    s32 n;
    func_020c8cec(data_02135fa0, data_021352b8, data_0214019c);
    data_02140190 = 0x2f;
    data_02140164 = 0;
    data_021401ac = 0;
    r             = func_02105c6c(func_020c8a4c);
    if (r == 0) {
        func_020c8cec(data_02135f88);
        return 1;
    }
    if (r != 2) {
        func_020c8cec(data_02135f74, data_021352b8,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    func_020c8cec(data_02135f58);
    n = data_02140184;
    while (data_02140190 != 0x30 && data_021401ac == 0 && n > 0) {
        func_020fbf10(0x101d0);
        data_02140190;
        n--;
    }
    return data_021401ac == 0;
}
