/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

static inline Fx32 FromInt(s32 i) {
    return Fx32(i << 12);
}

static inline Fx32 MulRaw(Fx32 a, s32 b) {
    return Fx32((s32) (((s64) a.v * b + 0x800) >> 12));
}

static inline Fx32 AddRaw(Fx32 a, s32 b) {
    return Fx32(a.v + b);
}

static inline s16 ScaleInt(s32 n, Fx32 k) {
    return (s16) ((s32) (((s64) (n << 12) * k.v + 0x800) >> 12) >> 12);
}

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
    s32 hour;
    s32 minute;
    s32 second;
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

struct Queue {
    u8 unk_00[8];
    s32 head;
    s32 tail;
};

struct Thing {
    u8 unk_00[0xa];
    u16 id;
    u8 unk_0c[0x128 - 0xc];
    u8 events[8];
    Queue *queue;
};

struct Pref {
    u16 *lines;
    s32 unk_04;
    u8 kind;
    u8 fav;
    u8 any;
    u8 unk_0b[9];
};

struct World {
    u8 unk_00[0xf4];
    s32 mode;
    Thing *player;
};

struct Room {
    u8 unk_000[0x300];
    u8 flags;
    u8 unk_301;
};

struct Odds {
    u16 v[5];
};

struct OwnerInfo {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nick[10];
    u16 nickLen;
    u16 comment[26];
    u16 commentLen;
};

struct Scr {
    s32 f0;
    s32 id;
};

struct Engine {
    u8 pad[0xdac];
    Scr *scr;
};

struct Phone {
    u8 active;
};

struct Game {
    u8 pad[0x5b];
    u8 level;
    u8 f5c;
    u8 mood;
    u8 pad5e[0x68 - 0x5e];
    s32 f68;
    u8 pad6c[0x2f60 - 0x6c];
    Money money;
    u8 pad2f70[8];
    u8 st;
    u8 pad2f79[0x3030 - 0x2f79];
    Phone phone;
    u8 pad3031[0x41f8 - 0x3031];
    u8 places[0x47f0 - 0x41f8];
    Date date;
    s32 now;
    const Date *GetClock() const {
        return &date;
    }
};

struct Ent {
    s32 kind;
    u8 slot;
    u8 cnt;
    u8 pad6[2];
};

struct Quest {
    u8 pad[0x2c];
    s32 id;
    u16 who;
    u16 place;
    u8 f34;
    u8 active;
    u8 pad36[0x4c - 0x36];
};

struct O;

extern "C" {
extern Game *data_0213e2f4;
extern World *data_0213e440;
extern Engine *data_02139e64;
extern const Pref data_02121808[];
extern Room data_0213e5d0[];
extern Odds data_02132724;

void func_0207d920(O *);
void func_0207e318(O *);
void func_0207eac4(O *);
void func_0207edd0(O *);
void func_0207fe88(O *);
void func_02081b88(O *);
void func_0207baec(O *);
void func_0207b5dc(O *);
void func_0207df4c(O *);
void func_0207e57c(O *, s32);
void func_02078c38(O *);
void func_02078e1c(O *, u8);
s32 func_0207bfc0(O *, s32);
s32 func_020645cc(Game *, s32);
void func_020645f4(Game *, s32, s32);
s32 func_0204c8b0(u32);
s32 func_0204cb3c(s32, s32);
u32 func_0204c9f8(s32);
s32 func_020734e4(void *, s32);
s32 func_02073344(void *);
void func_0205e320(Phone *, u16, s32, s32, Args *, Kinds *);
void func_02018af8(void *, s32, s32, s32);
void func_02095be4(Queue *, Thing *);
s32 func_02077c6c(s32 *, s32);
void func_020fbeb4(OwnerInfo *);
}

struct Slot {
    s32 time;
    s32 f4;
    u8 unk_08[8];
    s32 state;
    u8 unk_14[4];
    u16 id;
    u8 mood;
    u8 level;
    s8 score;
    u8 unk_1d[7];
    Thing *thing;
    u8 flags;
    u8 unk_29[3];

    void SetMood(u8 m, s32 notify) {
        u8 old   = mood;
        mood     = m;
        Thing *t = thing;
        if (t == 0) {
            return;
        }
        if (notify == 1 && (mood != 0 || old != 5)) {
            func_02018af8(t->events, 0x5f, mood, 2);
        }
        Queue *q = t->queue;
        if (q == 0) {
            return;
        }
        q->head = 0;
        q->tail = 0;
        func_02095be4(t->queue, t);
    }

    s32 LikesPlayer() {
        s32 x = 1;
        u16 k = data_0213e440->player->id;
        if (k == 0x3a || k == 0x3c) {
            x = 0;
        }
        const Pref *p = &data_02121808[id];
        u8 any        = p->any;
        u8 kind       = p->kind;
        if (x == kind || any == 0xff) {
            return 0;
        }
        return 1;
    }
};

struct O {
    Slot slots[57];
    s32 minute;
    s32 f9d0;
    s32 f9d4;
    s32 f9d8;
    s32 f9dc;
    s32 f9e0;
    Ent e[5];
    Quest quests[10];
    u8 padd04[5];
    u8 fd09;
    u8 fd0a;
    u8 fd0b;
};

/* id of the current screen, 0x32 when there is none */
static inline s32 ScrId(Engine *m) {
    return m->scr != 0 ? m->scr->id : 0x32;
}

static inline const Date *Today() {
    return &data_0213e2f4->date;
}

/* text line of a sim; everybody uses the lines of entry 16 on month 9, day 19 */
static inline s32 Line(const Slot *s, s32 n) {
    const Date *d = Today();
    if (d->month == 9 && (u16) d->day == 0x13) {
        return data_02121808[16].lines[n];
    }
    return data_02121808[s->id].lines[n];
}

static inline s32 PickCaller(O *o) {
    if (func_0204c8b0(40) != 0) {
        for (u8 i = 0; i < 10; i++) {
            if (o->quests[i].active != 0 && (o->quests[i].id == 0x868 || o->quests[i].id == 0x8b6)) {
                return (u8) o->quests[i].who;
            }
        }
    }
    return func_0207bfc0(o, 0x3f);
}

static inline s32 HasQuest(O *o, s32 id) {
    for (u8 i = 0; i < 10; i++) {
        if (o->quests[i].active != 0 && o->quests[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static inline void Send(O *o, u16 who, s32 text) {
    func_0205e320(&data_0213e2f4->phone, who, text, Line(&o->slots[who], 0), 0, 0);
}

/* Town update: once a minute room payments and phone calls, then the mood of every sim and the messages for special days. */
extern "C" void func_02079df8(O *o) {
    if (data_0213e2f4->st != 0) {
        func_0207d920(o);
        if (ScrId(data_02139e64) != 0x14) {
            func_0207e318(o);
        }
        func_0207eac4(o);
        func_0207edd0(o);
        func_0207fe88(o);
        func_02081b88(o);
        func_0207baec(o);
        func_0207b5dc(o);
    }
    if (func_020645cc(data_0213e2f4, 0x26) != 0 && o->slots[13].state != 3) {
        o->slots[13].state = 3;
    }
    if (o->minute != data_0213e2f4->GetClock()->minute) {
        o->minute = data_0213e2f4->GetClock()->minute;
        u16 rnd   = func_0204cb3c(0, 100);
        s32 done  = 0;
        if (data_0213e440->mode != 1 && func_020734e4(data_0213e2f4->places, 1) != 0) {
            for (u8 i = 0; i < 5; i++) {
                if (data_0213e5d0[i].flags & 1) {
                    u8 chance  = 0;
                    s16 amount = 0;
                    switch (data_0213e5d0[i].flags >> 3) {
                        case 0:
                            chance = 5;
                            amount = func_0204cb3c(25, 50);
                            break;
                        case 1:
                            chance = 20;
                            amount = func_0204cb3c(100, 150);
                            break;
                        case 2:
                            chance = 30;
                            amount = func_0204cb3c(150, 300);
                            break;
                        case 3:
                            chance = 20;
                            amount = func_0204cb3c(300, 600);
                            break;
                        case 4:
                            chance = 5;
                            amount = func_0204cb3c(750, 1500);
                            break;
                    }
                    u8 level = data_0213e2f4->level;
                    chance += level * 5;
                    amount = ScaleInt(amount, AddRaw(MulRaw(FromInt(level), 0xcc), 0x1000));
                    if (func_0204cb3c(0, 1000) <= chance) {
                        data_0213e5d0[i].flags = 0;
                        data_0213e5d0[i].flags |= 2;
                        done    = 1;
                        s32 who = func_0207bfc0(o, 0x3f);
                        Slot *s = &o->slots[who];
                        u8 mood = s->mood;
                        if (mood > 4) {
                            mood = 0;
                        }
                        s32 line = Line(s, mood + 4);
                        Args a;
                        Kinds k;
                        a.a = 0;
                        a.b = 0;
                        a.c = amount;
                        a.d = 0;
                        k.a = 1;
                        k.b = 1;
                        k.c = 1;
                        k.d = 1;
                        data_0213e2f4->money.Add(amount);
                        func_0205e320(&data_0213e2f4->phone, who, mood + 0x90c, line, &a, &k);
                    }
                }
            }
        }
        if (done == 0) {
            u8 cnt = 0;
            for (u8 i = 0; i < 5; i++) {
                if (o->e[i].slot != 0x3f && o->slots[o->e[i].slot].state == 5) {
                    cnt++;
                }
            }
            if (rnd < o->f9d0 + o->f9d8 * cnt) {
                s32 who = PickCaller(o);
                if (who != 0x3f && data_0213e2f4->st != 0) {
                    func_02078e1c(o, who);
                }
            } else if (func_0204c8b0((u16) o->f9d4) != 0 && func_020734e4(data_0213e2f4->places, 0x15) != 0) {
                if (HasQuest(o, 0x90b) == 0) {
                    func_02078c38(o);
                }
            }
        }
    }
    func_0207df4c(o);
    for (s32 i = 0; i < 57; i++) {
        Slot *s = &o->slots[i];
        if (s->f4 == 0x21) {
            func_0207e57c(o, i);
        }
        if ((s->flags & 1) == 0 && data_0213e2f4->now >= s->time && func_0204c9f8(10000) < 1 &&
            (s->state == 3 || s->state == 5 || s->state == 10)) {
            Odds w = data_02132724;
            if (data_0213e2f4->f68 == 1) {
                w.v[2] += 200;
            }
            w.v[2] += data_0213e2f4->mood * 10;
            if (data_02121808[i].fav != 7) {
                w.v[data_02121808[i].fav] += 100;
            }
            const Date *d = Today();
            if (d->month == 2 && (u16) d->day == 17) {
                w.v[0] += 50;
                w.v[1] -= 50;
                w.v[3] -= 50;
            } else if (d->month == 6 && (u16) d->day == 8) {
                if (s->score > 0) {
                    w.v[0] += 50;
                    w.v[2] += 50;
                    w.v[1] -= 50;
                    w.v[3] -= 50;
                } else {
                    w.v[0] -= 50;
                    w.v[2] -= 50;
                    w.v[1] += 50;
                    w.v[3] += 50;
                }
            } else if (d->month == 2 && (u16) d->day == 14) {
                w.v[2] += 200;
            } else if (d->month == 3 && (u16) d->day == 17) {
                w.v[4] += 200;
            }
            if (s->LikesPlayer() == 0) {
                w.v[2] = 0;
            }
            s32 sum = 0;
            for (s32 j = 0; j < 5; j++) {
                sum += w.v[j];
            }
            s32 r = func_0204cb3c(0, sum - 1);
            s32 k = 0;
            r -= w.v[0];
            while (r >= 0) {
                k++;
                r -= w.v[k];
            }
            if (k != s->mood && (i != 5 || func_02073344(data_0213e2f4->places) == 0)) {
                s->SetMood(k, 1);
                s->time = data_0213e2f4->now + 60;
            }
        }
        if (data_0213e2f4->st != 0) {
            if (func_020645cc(data_0213e2f4, 0x37) == 0 && o->fd0b == 0) {
                s32 x;
                o->fd0b = 1;
                x       = 0;
                if (func_02077c6c(&x, 0) != 0) {
                    Send(o, 0x2d, 0x72a);
                    func_020645f4(data_0213e2f4, 0x37, 1);
                }
            }
            OwnerInfo info;
            func_020fbeb4(&info);
            if (o->fd09 == 0) {
                const Date *d = Today();
                if (info.month == d->month && info.day == d->day) {
                    func_0205e320(&data_0213e2f4->phone, 0x10, 0x713, 0x217, 0, 0);
                    o->fd09 = 1;
                }
            }
            if (o->fd0a == 0) {
                const Date *d = Today();
                if (d->month == 9 && (u16) d->day == 19) {
                    func_0205e320(&data_0213e2f4->phone, 0x10, 0x714, 0x217, 0, 0);
                    o->fd0a = 1;
                } else if (d->month == 12 && (u16) d->day == 14) {
                    if (data_0213e440->mode != 4 && func_020645cc(data_0213e2f4, 0x37) == 0) {
                        Send(o, 0x2d, 0x715);
                        o->fd0a = 1;
                        func_020645f4(data_0213e2f4, 0x37, 1);
                    }
                } else if (d->month == 10 && (u16) d->day == 9) {
                    Send(o, 0x10, 0x716);
                    o->fd0a = 1;
                } else if (d->month == 1 && (u16) d->day == 4) {
                    Send(o, 0x17, 0x717);
                    o->fd0a = 1;
                } else if (d->month == 2 && (u16) d->day == 17) {
                    Send(o, 0x14, 0x718);
                    o->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 14) {
                    Send(o, 9, 0x719);
                    o->fd0a = 1;
                } else if (d->month == 1 && (u16) d->day == 28) {
                    if (func_020734e4(data_0213e2f4->places, 0x1c) != 0) {
                        Send(o, 5, 0x71a);
                        o->fd0a = 1;
                    }
                } else if (d->month == 8 && (u16) d->day == 7) {
                    Send(o, 0x15, 0x71b);
                    o->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 15) {
                    Send(o, 0xf, 0x71c);
                    o->fd0a = 1;
                } else if (d->month == 6 && (u16) d->day == 8) {
                    Send(o, 0x14, 0x71d);
                    o->fd0a = 1;
                } else if (d->month == 7 && (u16) d->day == 22) {
                    Send(o, 9, 0x71e);
                    o->fd0a = 1;
                } else if (d->month == 7 && (u16) d->day == 23) {
                    Send(o, 0x15, 0x71f);
                    o->fd0a = 1;
                } else if (d->month == 9 && (u16) d->day == 6) {
                    Send(o, 10, 0x720);
                    o->fd0a = 1;
                } else if (d->month == 10 && (u16) d->day == 16) {
                    Send(o, 0x2d, 0x721);
                    o->fd0a = 1;
                } else if (d->month == 10 && (u16) d->day == 31) {
                    Send(o, 8, 0x722);
                    o->fd0a = 1;
                } else if (d->month == 2 && (u16) d->day == 14) {
                    Send(o, 0x15, 0x723);
                    o->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 17) {
                    Send(o, 0x14, 0x724);
                    o->fd0a = 1;
                } else if (d->month == 3 && (u16) d->day == 21) {
                    Send(o, 9, 0x725);
                    o->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 7) {
                    Send(o, 0x15, 0x726);
                    o->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 21) {
                    Send(o, 10, 0x727);
                    o->fd0a = 1;
                } else if (d->month == 4 && (u16) d->day == 22) {
                    Send(o, 0x2d, 0x728);
                    o->fd0a = 1;
                } else if (d->month == 5 && (u16) d->day == 14) {
                    Send(o, 7, 0x729);
                    o->fd0a = 1;
                }
            }
        }
    }
}
