/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
    Date &operator=(const Date &o) {
        year  = o.year;
        month = o.month;
        day   = o.day;
        week  = o.week;
        return *this;
    }
};

struct Time {
    s32 hour;
    s32 minute;
    s32 second;
    Time &operator=(const Time &o) {
        hour   = o.hour;
        minute = o.minute;
        second = o.second;
        return *this;
    }
};

extern "C" s32 data_0212888c[];

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_0212888c[(u32) (month - 1)];
    if ((year & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return day + adj;
}

struct Stamp {
    s32 t;
    Stamp() :
        t(0x80000000) {}
    void Set(const Date *date, const Time *time) {
        t = (DateToDays(date->year + 2000, date->month, date->day) - 1) * 86400 + 0x80000000;
        t += time->minute * 60 + time->hour * 3600 + time->second;
    }
};

struct Volume {
    Fx32 a;
    Fx32 b;
};

struct Rec {
    s32 id;
    Volume pos;
    u16 fc;
    u8 fe;
    u8 ff;
    Stamp f10;
    Stamp f14;
    s32 f18;
    u8 name[0x10];
    u8 f2c;
    u8 pad2d[3];
};

struct Game {
    u8 o0[3];
    u8 pad3;
    u8 o4[7];
    u8 padb;
    u8 oc[0xc];
    u8 o18[0x50 - 0x18];
    u8 f50;
    u8 pad51[2];
    u8 name[0x11];
    u8 pad64[0x2164 - 0x64];
    u8 o2164[0x21dc - 0x2164];
    u8 o21dc[0x2f60 - 0x21dc];
    s32 f2f60;
    u8 pad2f64[0x2f70 - 0x2f64];
    Volume vol;
    u8 o2f78[0x2fa4 - 0x2f78];
    u8 o2fa4[0x3030 - 0x2fa4];
    u8 o3030[0x31c8 - 0x3030];
    u8 o31c8[0x41e4 - 0x31c8];
    u8 o41e4[0x41f8 - 0x41e4];
    u8 o41f8[0x4530 - 0x41f8];
    u8 o4530[0x45e4 - 0x4530];
    u8 o45e4[0x4620 - 0x45e4];
    u8 o4620[0x4648 - 0x4620];
    u8 o4648[0x467c - 0x4648];
    s32 f467c[12];
    u8 o46ac[3][0x10];
    u8 o46dc[3][0x40];
    u8 pad479c[4];
    u8 o47a0[4];
    u8 pad47a4[8];
    u8 o47ac[0x28];
    Date d1;
    Time t1;
    Date d2;
    Time t2;
    s32 f480c;
    s32 f4810;
    u8 f4814[0xb];
};

struct Glob {
    Rec *cur;
    s32 f4;
    u8 pad[0x94];
    s32 f9c;
    s32 fa0;
    s32 fa4;
};

extern "C" {
extern Glob data_0213d7b0;
extern Rec data_0213d7b8[];
extern u8 *data_0213d868;
extern void *data_02139fa4;
extern Game *data_0213e434;

void func_0204d3a8(void *, s32);
Date func_020d9920(Stamp *);
Time func_020d9868(Stamp *);
void func_0210823c(void *, void *);
void func_0205eb50(void *);
void func_0208365c(void *);
void func_020775f4(void *);
void func_02072db4(void *);
void func_02082c60(void *);
void func_02078698(void *);
void func_020746d4(void *);
void func_02074684(void *);
void func_0205df0c(void *);
void func_020a3b14(void *);
void func_02075b0c(void *);
void func_0205ee20(void *);
void func_0206376c(void *);
void func_02073fbc(void *);
void func_02089df4(void *);
void func_02056124(Volume *, Fx32, s32);
void func_02056208(Volume *, Fx32);
s32 func_0204e230(void *, s32, s32, s32);
void func_0204e5ec(void *, s32, s32, s32, void *, s32, s32, s32);
void func_02046384(void *, s32, s32);
void func_02048108(void *, s32, s32, s32, s32, s32);
void func_02077fa4(void *, Stamp *, Stamp *);
void func_02072fec(void *, Stamp, Stamp);

void func_020648b0(Game *g) {
    Rec rec;
    s32 magic;
    s32 i;
    s32 j;

    func_0204d3a8(&rec, 0x30);
    g->d1    = func_020d9920(&rec.f10);
    g->t1    = func_020d9868(&rec.f10);
    g->f2f60 = rec.f18;
    func_0210823c(g->name, rec.name);
    g->f50 = rec.f2c;
    func_0204d3a8(g->o0, 3);
    func_0204d3a8(g->o4, 7);
    func_0204d3a8(g->f4814, 0xb);
    func_0204d3a8(g->o47a0, 4);
    func_0204d3a8(g->f467c, 0x30);
    func_0204d3a8(g->o47ac, 0x28);
    func_0205eb50(g->oc);
    func_0208365c(g->o18);
    func_020775f4(g->o2f78);
    func_02072db4(g->o41f8);
    func_02082c60(g->o2fa4);
    func_02078698(g->o21dc);
    func_020746d4(g->o2164);
    func_02074684(&g->f2f60);
    func_0205df0c(g->o3030);
    func_020a3b14(g->o31c8);
    func_02075b0c(g->o41e4);
    func_0205ee20(g->o4530);
    func_0206376c(g->o4620);
    func_02073fbc(g->o45e4);
    func_02089df4(g->o4648);
    for (i = 0; i < 3; i++) {
        func_0204d3a8(g->o46dc[i], 0x40);
    }
    func_0204d3a8(&magic, 4);
    data_0213d7b0.f9c = data_0213d7b0.fa4;
    data_0213d7b0.cur = &data_0213d7b8[data_0213d7b0.f9c];
    func_02056124(&g->vol, g->vol.b, 0);
    func_02056208(&g->vol, g->vol.a);
    for (j = 0; j < 3; j++) {
        if (func_0204e230(data_0213d868, 2, data_0213d7b0.fa4, j) != 0) {
            func_0204e5ec(data_0213d868, 2, data_0213d7b0.fa4, j, g->o46ac[j], 0x10, 0, 0);
        } else {
            func_02046384(g->o46ac[j], 0, 0x10);
        }
    }
    func_02048108(data_02139fa4, 2, 0, 6, g->f50, 0);
    func_02048108(data_02139fa4, 0xc, 1, 0, 0, 0);
    {
        Stamp now;
        const Date *pd = &g->d2;
        const Time *pt = &g->t2;
        now.Set(pd, pt);
        func_02077fa4(data_0213e434->o21dc, &rec.f14, &now);
        func_02072fec(data_0213e434->o41f8, rec.f14, now);
    }
}
}
