/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Date {
    s32 year, month, day, week;
} Date;
typedef struct Time {
    s32 hour, min, sec;
} Time;
extern u32 *data_0213d7a0;
extern s32 data_0213d7a8;
extern u32 data_0213d7ac;
extern s32 data_0213d794;
extern s32 data_0213d798;
extern u32 *data_0213d79c;
extern u32 *func_020465f8(s32, s32, s32);
extern void func_02103110(Date *, Time *);

static inline void Seed(u32 seed) {
    u32 x = seed | 1, *s = data_0213d7a0;
    int j;
    data_0213d7ac = seed;
    for (data_0213d798 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d798 = 0x26f;
    data_0213d79c = data_0213d7a0 + 1;
}

void func_0204ccf8(void) {
    Date d;
    Time t;
    u32 seed;
    data_0213d7a0 = func_020465f8(0x9c4, 3, 4);
    func_02103110(&d, &t);
    data_0213d794 = -1;
    seed          = (t.sec << 24) + (t.hour << 16) + (t.min << 8) + ((d.day + d.month) << 4) + t.sec;
    data_0213d7a8++;
    *(s32 *) &data_0213d7ac = seed;
    Seed(seed);
}
