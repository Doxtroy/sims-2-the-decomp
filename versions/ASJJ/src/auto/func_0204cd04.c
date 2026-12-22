/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Date {
    s32 year, month, day, week;
} Date;
typedef struct Time {
    s32 hour, min, sec;
} Time;
extern u32 *data_0213d280;
extern s32 data_0213d288;
extern u32 data_0213d28c;
extern s32 data_0213d274;
extern s32 data_0213d278;
extern u32 *data_0213d27c;
extern u32 *func_0204660c(s32, s32, s32);
extern void func_02102bfc(Date *, Time *);

static inline void Seed(u32 seed) {
    u32 x = seed | 1, *s = data_0213d280;
    int j;
    data_0213d28c = seed;
    for (data_0213d278 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d278 = 0x26f;
    data_0213d27c = data_0213d280 + 1;
}

void func_0204cd04(void) {
    Date d;
    Time t;
    u32 seed;
    data_0213d280 = func_0204660c(0x9c4, 3, 4);
    func_02102bfc(&d, &t);
    data_0213d274 = -1;
    seed          = (t.sec << 24) + (t.hour << 16) + (t.min << 8) + ((d.day + d.month) << 4) + t.sec;
    data_0213d288++;
    *(s32 *) &data_0213d28c = seed;
    Seed(seed);
}
