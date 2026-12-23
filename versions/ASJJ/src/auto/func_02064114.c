/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
} Date;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} Time;

extern u8 *data_0213df5c;
extern s32 data_021283b8[];
void func_0204d1f0(void *);
void func_02077f70(void *, void *, void *);
typedef struct {
    u32 v;
} W32;
void func_02072fdc(void *, W32, W32);

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 y    = year - 2000;
    s32 days = y * 365 + (y >> 2) + day + data_021283b8[(u32) (month - 1)];
    s32 adj;
    if ((y & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return days + adj;
}

static inline s32 Conv(Date *date, Time *time) {
    s32 days = DateToDays(date->year + 2000, date->month, date->day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

void func_02064114(u8 *o) {
    func_0204d1f0(o + 0x47f8);
    *(s32 *) (o + 0x4814) = Conv((Date *) (data_0213df5c + 0x47f8), (Time *) (data_0213df5c + 0x4808));
    func_02077f70(o + 0x21e4, o + 0x4818, o + 0x4814);
    func_02072fdc(o + 0x4200, *(W32 *) (o + 0x4818), *(W32 *) (o + 0x4814));
}
