/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u8 *func_02051720(u8 *, s32);
s32 func_0205134c(s32, s32, s32, u8 *, s32);
void func_02046398(void *, s32, s32);

/* Draws the next line of a text: cuts it at the width arg3 (at most *arg6 characters), then skips the line feed and the
   spaces after it. */
s32 func_02051464(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 **arg4, s32 arg5, s32 *arg6) {
    u8 buf[0x64];
    u8 *e;
    u8 *s;
    u8 *d;

    s = *arg4;
    func_02046398(buf, 0, 0x60);
    e = func_02051720(s, arg3);
    if (e != 0) {
        s = *arg4;
        d = buf;
        while (s != e && *arg6 != 0) {
            if (*s == 0x40 || *s >= 0xF0) {
                *d++ = *s++;
            }
            *d++ = *s++;
            *arg6 -= 1;
        }
        *d    = 0;
        *arg4 = s;
        arg0  = func_0205134c(arg0, arg1, arg2, buf, arg5);
        s     = *arg4;
        if (*s == 0xa) {
            *arg4 = s + 1;
        }
        if (**arg4 == 0x20) {
            do {
                *arg4 += 1;
            } while (**arg4 == 0x20);
        }
    }
    return arg0;
}
