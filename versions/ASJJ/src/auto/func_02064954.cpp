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

extern "C" s32 data_021283b8[];

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 adj;
    year -= 2000;
    day += year * 365 + (year >> 2);
    day += data_021283b8[(u32) (month - 1)];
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
    u8 name[0x19];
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
extern Glob data_0213d290;
extern Rec data_0213d298[];
extern u8 *data_0213d348;
extern void *data_02139a84;
extern Game *data_0213df5c;

void func_0204d344(void *, s32);
Date func_020d940c(Stamp *);
Time func_020d9354(Stamp *);
void func_02107d28(void *, void *);
void func_0205ec68(void *);
void func_02083524(void *);
void func_020775c8(void *);
void func_02072da4(void *);
void func_02082b18(void *);
void func_02078664(void *);
void func_020746bc(void *);
void func_0207466c(void *);
void func_0205e024(void *);
void func_020a3924(void *);
void func_02075ae0(void *);
void func_0205ef38(void *);
void func_02063840(void *);
void func_02073fa4(void *);
void func_02089ce0(void *);
void func_02056334(Volume *, Fx32, s32);
void func_02056418(Volume *, Fx32);
s32 func_0204e1cc(void *, s32, s32, s32);
void func_0204e588(void *, s32, s32, s32, void *, s32, s32, s32);
void func_02046398(void *, s32, s32);
void func_0204811c(void *, s32, s32, s32, s32, s32);
void func_02077f70(void *, Stamp *, Stamp *);
void func_02072fdc(void *, Stamp, Stamp);

void func_02064954(Game *g) {
    Rec rec;
    s32 magic;
    s32 i;
    s32 j;

    func_0204d344(&rec, 0x30);
    g->d1    = func_020d940c(&rec.f10);
    g->t1    = func_020d9354(&rec.f10);
    g->f2f60 = rec.f18;
    func_02107d28(g->name, rec.name);
    g->f50 = rec.f2c;
    func_0204d344(g->o0, 3);
    func_0204d344(g->o4, 7);
    func_0204d344(g->f4814, 0xb);
    func_0204d344(g->o47a0, 4);
    func_0204d344(g->f467c, 0x30);
    func_0204d344(g->o47ac, 0x28);
    func_0205ec68(g->oc);
    func_02083524(g->o18);
    func_020775c8(g->o2f78);
    func_02072da4(g->o41f8);
    func_02082b18(g->o2fa4);
    func_02078664(g->o21dc);
    func_020746bc(g->o2164);
    func_0207466c(&g->f2f60);
    func_0205e024(g->o3030);
    func_020a3924(g->o31c8);
    func_02075ae0(g->o41e4);
    func_0205ef38(g->o4530);
    func_02063840(g->o4620);
    func_02073fa4(g->o45e4);
    func_02089ce0(g->o4648);
    for (i = 0; i < 3; i++) {
        func_0204d344(g->o46dc[i], 0x40);
    }
    func_0204d344(&magic, 4);
    data_0213d290.f9c = data_0213d290.fa4;
    data_0213d290.cur = &data_0213d298[data_0213d290.f9c];
    func_02056334(&g->vol, g->vol.b, 0);
    func_02056418(&g->vol, g->vol.a);
    for (j = 0; j < 3; j++) {
        if (func_0204e1cc(data_0213d348, 2, data_0213d290.fa4, j) != 0) {
            func_0204e588(data_0213d348, 2, data_0213d290.fa4, j, g->o46ac[j], 0x10, 0, 0);
        } else {
            func_02046398(g->o46ac[j], 0, 0x10);
        }
    }
    func_0204811c(data_02139a84, 2, 0, 6, g->f50, 0);
    func_0204811c(data_02139a84, 0xc, 1, 0, 0, 0);
    {
        Stamp now;
        const Date *pd = &g->d2;
        const Time *pt = &g->t2;
        now.Set(pd, pt);
        func_02077f70(data_0213df5c->o21dc, &rec.f14, &now);
        func_02072fdc(data_0213df5c->o41f8, rec.f14, now);
    }
}
}
