/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Time {
    u32 hour;
    s32 minute;
    s32 second;
};

extern "C" {
extern char data_02138708[];
extern char data_0213870c[];
extern char data_02138714[];
extern char data_02138718[];

Date func_020d9920(s32 *t);
s32 func_020f5cc0(s32, s32);
int func_0210823c(char *, const char *, ...);
char *func_02052258(s32);
char *func_020d9320(s32 *t, char *out, const char *fmt);
}

static inline Time ToTime(s32 *t) {
    Time r;
    s32 v;
    s32 s;
    s32 m;

    v = *t;
    if (v < 0) {
        s = func_020f5cc0(v + 0x80000000, 0x15180);
    } else {
        s = func_020f5cc0(v + 0x2D7F, 0x15180);
    }
    m        = func_020f5cc0(s, 0xE10);
    r.hour   = s / 0xE10;
    r.minute = m / 0x3C;
    r.second = func_020f5cc0(m, 0x3C);
    return r;
}

static inline char *DayShort(s32 week) {
    s32 id = week + 0x8f;
    return func_02052258(id);
}

static inline char *DayLong(s32 week) {
    s32 id = week + 0x88;
    return func_02052258(id);
}

static inline char *MonthLong(s32 month) {
    s32 id = month + 0x96;
    return func_02052258(id);
}

static inline char *MonthShort(s32 month) {
    s32 id = month + 0xa2;
    return func_02052258(id);
}

static inline char *AmPmLower(u32 hour) {
    s32 id = (hour > 11) + 0xb2;
    return func_02052258(id);
}

static inline char *AmPmUpper(u32 hour) {
    s32 id = (hour > 11) + 0xb0;
    return func_02052258(id);
}

static inline s32 Hour12(s32 hour) {
    s32 h = func_020f5cc0(hour, 12);
    return (h == 0 ? 1 : 0) * 12 + h;
}

/* Formats a timestamp with a PHP date()-like format string. */
char *func_020d9320(s32 *t, char *out, const char *fmt) {
    Date date = func_020d9920(t);
    Time time = ToTime(t);
    char buf[64];
    char *start = out;
    char *src   = buf;

    func_0210823c(buf, data_02138708, fmt);
    while (*src != 0) {
        if (*src != '%') {
            *out++ = *src++;
            continue;
        }
        switch (src[1]) {
            case 'd':
                out += func_0210823c(out, data_0213870c, date.day);
                break;
            case 'D':
                out += func_0210823c(out, data_02138708, DayShort(date.week));
                break;
            case 'j':
                out += func_0210823c(out, data_02138714, date.day);
                break;
            case 'l':
                out += func_0210823c(out, data_02138708, DayLong(date.week));
                break;
            case 'w':
                out += func_0210823c(out, data_02138714, date.week);
                break;
            case 'F':
                out += func_0210823c(out, data_02138708, MonthLong(date.month));
                break;
            case 'm':
                out += func_0210823c(out, data_0213870c, date.month);
                break;
            case 'M':
                out += func_0210823c(out, data_02138708, MonthShort(date.month));
                break;
            case 'n':
                out += func_0210823c(out, data_02138714, date.month);
                break;
            case 'Y':
                out += func_0210823c(out, data_02138718, date.year);
                break;
            case 'y':
                out += func_0210823c(out, data_0213870c, date.year);
                break;
            case 'a':
                out += func_0210823c(out, data_02138708, AmPmLower(time.hour));
                break;
            case 'A':
                out += func_0210823c(out, data_02138708, AmPmUpper(time.hour));
                break;
            case 'g':
                out += func_0210823c(out, data_02138714, Hour12(time.hour));
                break;
            case 'G':
                out += func_0210823c(out, data_02138714, time.hour);
                break;
            case 'h':
                out += func_0210823c(out, data_0213870c, Hour12(time.hour));
                break;
            case 'H':
                out += func_0210823c(out, data_0213870c, time.hour);
                break;
            case 'i':
                out += func_0210823c(out, data_0213870c, time.minute);
                break;
            case 's':
                out += func_0210823c(out, data_0213870c, time.second);
                break;
            case '%':
                *out++ = '%';
                break;
            case 0:
                return start;
            default:
                return start;
        }
        src += 2;
    }
    *out = 0;
    return start;
}
