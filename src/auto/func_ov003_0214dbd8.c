/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

typedef struct {
    s32 v;
} Fx;
typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[8];
} P16;
typedef struct Ctl {
    u32 f0;
    u32 flags;
    u8 unk_08[0x48];
    s32 x;
    s32 y;
} Ctl;
typedef struct Arr {
    Ctl *c[12];
} Arr;
typedef struct Info {
    u8 unk_00[0x48];
    void *sim[11];
    u16 f74;
    u16 f76;
} Info;
typedef struct Obj {
    u32 vt;
    Info *info;
    Arr *arr;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 state;
    u8 timer;
    u8 shown;
} Obj;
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
typedef struct {
    Date d;
    Time t;
} DateTime;
typedef struct {
    u8 unk_00[0x47c4];
    s32 f47c4;
} Game;
typedef struct {
    u8 unk_00[8];
    s32 f8;
} Bg;

void func_02051a50(s32, s32, s32);
void *func_02052258(s32);
void func_0205166c(s32, s32, s32, s32, void *, s32);
s32 func_ov003_0214a50c(void *, s32, P2 *, s32, s32, s32);
void func_ov003_0214a42c(void *, u16);
s32 func_ov003_0214dad0(Obj *);
void func_0200e9d0(void *, u16, s32);
void func_0204d268(DateTime *);
void func_0204d254(DateTime *);
void func_0204d264(DateTime *);
Bg *func_020480c4(void *, s32);
void func_02048128(void *, s32, s32, s32, s32);
void func_0204818c(void *, s32, s32, s32, s32);
extern P16 data_ov003_02150b70;
extern Game *data_0213e434;
extern void *data_02139fa4;

static inline void Init(Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Get(Fx b) {
    return b.v;
}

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

static inline s32 DateToSeconds(DateTime *dt) {
    Time *time = &dt->t;
    s32 days   = DateToDays(dt->d.year + 2000, dt->d.month, dt->d.day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

void func_ov003_0214dbd8(Obj *o) {
    Fx x;
    Fx y;
    DateTime dt;
    P16 buf;
    s32 r;
    s32 n;
    s32 m;

    if (o->shown == 0) {
        o->shown = 1;
        func_02051a50(3, 0, -1);
        func_0205166c(1, 0x93, 0x18, 0x9c, func_02052258(0xa48), 1);
    }
    if (o->state == 0) {
        buf = data_ov003_02150b70;
        r   = func_ov003_0214a50c(o->info, 8, buf.p, 0x12, 0x24, 1);
        if (r != -1) {
            func_ov003_0214a42c(o->info, r + 4);
            Init(&x, buf.p[r].x << 12);
            o->arr->c[4]->x = Get(x);
            Init(&y, buf.p[r].y << 12);
            o->arr->c[4]->y = Get(y);
        }
        if (r != -1) {
            return;
        }
        func_ov003_0214dad0(o);
        return;
    }
    o->timer--;
    if (o->timer == 0) {
        if (o->state == 2) {
            func_0200e9d0(o->info->sim[o->info->f76], o->f10, 1);
            func_ov003_0214a42c(o->info, 0xffff);
        } else {
            func_0204d268(&dt);
            func_0204d254(&dt);
            data_0213e434->f47c4 = DateToSeconds(&dt);
            func_0204d264(&dt);
        }
        func_02048128(data_02139fa4, 2, 0x10, func_020480c4(data_02139fa4, 0)->f8, 0);
        func_0204818c(data_02139fa4, 0xc, 0, 0, 0);
    } else if (o->timer == 0xf) {
        n = o->state >> 1;
        m = n + 2;
        o->arr->c[n]->flags |= 1;
        o->arr->c[m]->flags &= ~1;
    }
}
