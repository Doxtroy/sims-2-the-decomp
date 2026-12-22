/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void func_020c87d4(const char *fmt, ...);
extern s32 func_02105758(void *cb);
extern void func_020fb9fc(u32 n);
extern void func_020c8534(void);

extern s32 data_0213fcc4;
extern char data_02135a8c[];
extern char data_02134da4[];
extern volatile s32 data_0213fcb8;
extern u8 data_0213fc8c;
extern volatile s32 data_0213fcd4;
extern char data_02135a74[];
extern char *data_02135698[23];
extern char data_02134d30[];
extern char data_02135a60[];
extern char data_02135a44[];
extern s32 data_0213fcac;

s32 func_020c83d4(void) {
    s32 r;
    s32 n;
    func_020c87d4(data_02135a8c, data_02134da4, data_0213fcc4);
    data_0213fcb8 = 0x2f;
    data_0213fc8c = 0;
    data_0213fcd4 = 0;
    r             = func_02105758(func_020c8534);
    if (r == 0) {
        func_020c87d4(data_02135a74);
        return 1;
    }
    if (r != 2) {
        func_020c87d4(data_02135a60, data_02134da4,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    func_020c87d4(data_02135a44);
    n = data_0213fcac;
    while (data_0213fcb8 != 0x30 && data_0213fcd4 == 0 && n > 0) {
        func_020fb9fc(0x101d0);
        data_0213fcb8;
        n--;
    }
    return data_0213fcd4 == 0;
}
