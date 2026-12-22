/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213df5c[];

s32 func_0204d13c(u8 *a);
s32 func_02088134(u32 a, s32 b);
void func_020d4f38(void);
void func_020a7eb8(s32 a, s32 b);
void func_020d4b78(void);

void func_02084bd0(u8 *arg0) {
    u8 *b;
    u32 flags;
    u32 r0v;
    s32 x;

    b     = *(u8 **) data_0213df5c;
    flags = *(u32 *) b;
    r0v   = b[*(u32 *) (arg0 + 4) + 0x4000 + 0x4a4];
    if (flags & 0x20) {
        r0v = 0x16;
    } else if (r0v == 0x2A) {
        x   = func_0204d13c(b + 0x47f8);
        r0v = func_02088134(*(u32 *) (arg0 + 4), x);
    }
    if (r0v < 0x2A) {
        func_020d4f38();
        return;
    }
    if (r0v > 0x2A) {
        func_020a7eb8(r0v - 0x2B, 0);
        return;
    }
    func_020d4b78();
}
