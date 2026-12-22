/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Date {
    s32 year, month, day, week;
} Date;
typedef struct Time {
    s32 hour, min, sec;
} Time;
extern u32 *data_0213d660;
extern s32 data_0213d668;
extern u32 data_0213d66c;
extern s32 data_0213d654;
extern s32 data_0213d658;
extern u32 *data_0213d65c;
extern u32 *func_02046580(s32, s32, s32);
extern void func_02102fd4(Date *, Time *);

static inline void Seed(u32 seed) {
    u32 x = seed | 1, *s = data_0213d660;
    int j;
    data_0213d66c = seed;
    for (data_0213d658 = 0, *s++ = x, j = 0x270; --j; *s++ = (x *= 69069))
        ;
    data_0213d658 = 0x26f;
    data_0213d65c = data_0213d660 + 1;
}

void func_0204cc80(void) {
    Date d;
    Time t;
    u32 seed;
    data_0213d660 = func_02046580(0x9c4, 3, 4);
    func_02102fd4(&d, &t);
    data_0213d654 = -1;
    seed          = (t.sec << 24) + (t.hour << 16) + (t.min << 8) + ((d.day + d.month) << 4) + t.sec;
    data_0213d668++;
    *(s32 *) &data_0213d66c = seed;
    Seed(seed);
}
