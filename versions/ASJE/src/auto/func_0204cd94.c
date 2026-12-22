/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u8 func_02052210(void);
u8 *func_020521e0(s32);

/* Expands a time format string into out: @h hours, @m minutes, @s seconds, @a or @A the am/pm letter (which also
   selects the 12-hour clock). Returns the start of the text. */
s8 *func_0204cd94(void *arg0, u8 hour, u8 min, u8 sec, u8 *out, s32 id) {
    u8 *fmt;
    s8 *p;
    u8 c;
    s32 half = 0;

    if (func_02052210() != 1 && id == 0x1e) {
        fmt = func_020521e0(0x20);
    } else {
        fmt = func_020521e0(id);
    }
    p = (s8 *) fmt;
    c = *p;
    while (c != 0) {
        if (c == '@') {
            c = *++p;
            if (c == 'a' || c == 'A') {
                half = 1;
                break;
            }
        }
        c = *++p;
    }
    p = (s8 *) out;
    for (; *fmt; fmt++) {
        if (*fmt == '@') {
            fmt++;
            switch (*fmt) {
                case 'a':
                    if (hour < 12) {
                        *out++ = 'a';
                    } else {
                        *out++ = 'p';
                    }
                    break;
                case 'A':
                    if (hour < 12) {
                        *out++ = 'A';
                    } else {
                        *out++ = 'P';
                    }
                    break;
                case 'h':
                case 'H':
                    if (half) {
                        if (hour > 12) {
                            if (hour >= 22) {
                                *out++ = '1';
                            } else {
                                *out++ = ' ';
                            }
                            *out++ = (hour - 12) % 10 + '0';
                        } else if (hour != 0) {
                            if (hour > 9) {
                                *out++ = '1';
                            } else {
                                *out++ = ' ';
                            }
                            *out++ = hour % 10 + '0';
                        } else {
                            *out++ = '1';
                            *out++ = '2';
                        }
                        fmt++;
                    } else {
                        *out++ = hour / 10 + '0';
                        *out++ = hour % 10 + '0';
                        fmt++;
                    }
                    break;
                case 'm':
                case 'M':
                    *out++ = min / 10 + '0';
                    *out++ = min % 10 + '0';
                    fmt++;
                    break;
                case 's':
                case 'S':
                    *out++ = sec / 10 + '0';
                    *out++ = sec % 10 + '0';
                    fmt++;
                    break;
            }
            if (func_02052210() == 1 && id == 0x20) {
                *out++ = *fmt;
            }
        } else {
            *out++ = *fmt;
        }
    }
    *out = 0;
    return p;
}
