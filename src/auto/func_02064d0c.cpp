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

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

typedef struct Pair {
    Fx32 a;
    Fx32 b;
    Pair &operator=(const Pair &o) {
        a = o.a;
        b = o.b;
        return *this;
    }
} Pair;

typedef struct {
    s32 id;
    Pair pos;
    u16 fc;
    u8 fe;
    u8 ff;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 name[0x10];
    u8 f2c;
} Rec;

typedef struct {
    u8 *f0;
    u8 pad[0x98];
    s32 f9c;
    s32 fa0;
    s32 fa4;
} Glob;

extern "C" {
extern Glob data_0213d7b0;
extern s32 data_0212888c[];
void func_0210823c(void *, void *);
void func_0204d298(void *, s32);
}

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 y    = year - 2000;
    s32 days = y * 365 + (y >> 2) + day + data_0212888c[(u32) (month - 1)];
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

extern "C" void func_02064d0c(u8 *o, Rec *r) {
    Date *d1;
    Time *t1;
    Date *d2;
    Time *t2;

    r->id  = data_0213d7b0.fa0++;
    r->fe  = data_0213d7b0.fa4;
    r->pos = *(Pair *) (o + 0x2f70);
    if (data_0213d7b0.f9c == -1) {
        r->fc = *(s32 *) (o + 0x47a4);
    } else {
        r->fc = *(u16 *) (data_0213d7b0.f0 + 0xc) | *(s32 *) (o + 0x47a4);
    }
    r->f18 = *(s32 *) (o + 0x2f60);
    d1     = (Date *) (o + 0x47d4);
    t1     = (Time *) (o + 0x47e4);
    r->f10 = Conv(d1, t1);
    d2     = (Date *) (o + 0x47f0);
    t2     = (Time *) (o + 0x4800);
    r->f14 = Conv(d2, t2);
    func_0210823c(r->name, o + 0x53);
    r->f2c = o[0x50];
    func_0204d298(r, 0x30);
}
