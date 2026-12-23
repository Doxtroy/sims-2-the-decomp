/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Args {
    s32 a, b, c, d;
};

struct Kinds {
    u8 a, b, c, d;
};

struct Date {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
};

struct Time {
    s32 hour;
    s32 minute;
    s32 second;
};

struct Scr {
    s32 f0;
    s32 id;
};

struct Mgr {
    u8 pad[0xdac];
    Scr *scr;
};

struct Game {
    s32 flags;
    u8 pad4[0x46dc - 4];
    u8 rings[3][0x40];
    u8 pad479c[0x47f0 - 0x479c];
    s32 clock[7];
};

extern "C" {
extern Mgr *data_02139fa4;
extern Game *data_0213e434;
extern s32 data_0212888c[];

void func_020d5268(s32 a);
void func_020a7e8c(s32 a);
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

struct Stamp {
    s32 v;
    void Set(const Date *date, const Time *time) {
        s32 days = DateToDays(date->year + 2000, date->month, date->day);
        v        = (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
    }
};

struct Msg {
    Stamp time;
    Args args;
    Kinds kinds;
    s32 text;
    u16 sim;
    u8 used;
    u8 seen;
    s32 icon;
};

struct Phone {
    u8 active;
    u8 f1;
    s16 timer;
    u8 busy;
    u8 f5;
    u8 pad6[2];
    Msg msgs[10];
    Msg cur;
    u8 count;
    u8 ring;
};

static inline void Push(Phone *o, Msg *m) {
    u8 i = 0;
    do {
        if (o->msgs[i].used == 0) {
            o->msgs[i]      = *m;
            o->msgs[i].seen = 0;
            o->active       = 1;
            o->count        = 0;
            break;
        }
        i++;
    } while (i < 10);
}

static inline void Init(Msg *m) {
    m->time.v  = 0x80000000;
    m->text    = 0;
    m->sim     = 0;
    m->used    = 1;
    m->seen    = 0;
    m->icon    = 0x47;
    m->args.a  = 0;
    m->args.b  = 0;
    m->args.c  = 0;
    m->args.d  = 0;
    m->kinds.b = 0;
    m->kinds.a = 0;
    m->kinds.c = 0;
    m->kinds.d = 0;
}

static inline s32 ScrId(Mgr *m) {
    return m->scr != 0 ? m->scr->id : 0x32;
}

extern "C" void func_0205e398(Phone *o, u16 sim, s32 text, s32 icon, Args *args, Kinds *kinds) {
    Msg m;

    if (o->cur.used != 0) {
        Push(o, &o->cur);
    }
    o->active = 0;
    if (o->busy == 0 && ScrId(data_02139fa4) == 12) {
        o->timer = 100;
        if (o->ring < 4 && (data_0213e434->flags & 0x20) == 0) {
            func_020d5268(o->ring + 0x19);
        } else if ((data_0213e434->flags & 0x20) == 0) {
            s32 t = o->ring - 4;
            if (data_0213e434->rings[t][0xf] != 0) {
                func_020a7e8c(t);
                o->timer = 200;
            } else {
                o->ring = 0;
                func_020d5268(o->ring + 0x19);
            }
        }
        o->cur.sim  = sim;
        o->cur.used = 1;
        o->cur.text = text;
        {
            s32 now  = (s32) data_0213e434->clock;
            s32 time = now + 0x10;
            o->cur.time.Set((Date *) now, (Time *) time);
        }
        o->cur.icon = icon;
        if (args != 0) {
            o->cur.args.a = args->a;
            o->cur.args.b = args->b;
            o->cur.args.c = args->c;
            o->cur.args.d = args->d;
        }
        if (kinds != 0) {
            o->cur.kinds.a = kinds->a;
            o->cur.kinds.b = kinds->b;
            o->cur.kinds.c = kinds->c;
            o->cur.kinds.d = kinds->d;
        }
        o->count = 0;
    } else {
        Init(&m);
        m.sim  = sim;
        m.used = 1;
        m.text = text;
        {
            s32 now  = (s32) data_0213e434->clock;
            s32 time = now + 0x10;
            m.time.Set((Date *) now, (Time *) time);
        }
        m.icon = icon;
        if (args != 0) {
            m.args.a = args->a;
            m.args.b = args->b;
            m.args.c = args->c;
            m.args.d = args->d;
        }
        if (kinds != 0) {
            m.kinds.a = kinds->a;
            m.kinds.b = kinds->b;
            m.kinds.c = kinds->c;
            m.kinds.d = kinds->d;
        }
        Push(o, &m);
    }
}
