/* compiler: 1.2/sp2p3 */
#include "m2c.h"

class Alloc {};

struct Entry {
    u8 pad0[0x4a];
    u8 len;
    u8 pad4b[5];
    u16 name[0x38];
    s32 timer;
};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    u32 size() const {
        return count;
    }
};

struct Rc {
    u16 x, y, w, h;
};

struct Pos {
    s16 x, y;
};

struct Spr {
    s32 x0;
    u32 flags;
};

struct Btn {
    Spr *a;
    s32 pad4;
    Spr *b;
    s32 padc;
};

struct Menu {
    u8 pad0[0x24];
    s32 state;
    u8 pad28[6];
    u16 count;
    u8 pad30[8];
    s32 x38;
    u8 pad3c[8];
    Spr *x44;
    Spr *x48;
    u8 pad4c[4];
    Btn btn[4];
};

extern "C" {
char *func_020521e0(s32);
int func_02108100(char *, const char *, ...);
void func_020cbef8(const char *, ...);
Entry *func_020cbf04(EntryVec *, Entry *, Alloc);
void func_0204630c(void *, s32, u32);
void func_0203c7cc(s32, s32, s32, s32, s32);
void func_020512c0(s32, s32, s32, char *, s32);
void func_020c6e78(void);
s32 func_020c482c(s32, void *, s32);
void func_020d5880(s32);
void func_02048090(s32, s32, s32, s32, s32, s32);
void func_020c3fd4(void *, s32, s32);
void func_020c718c(void);
s32 func_020c452c(void);
s32 func_020c809c(void);
void func_020467cc(s32);

extern EntryVec data_02140084;
extern const char data_021369ec[];
extern const Pos data_02127818[];
extern const Rc data_02127838[];
extern u8 *data_0213d81c;
extern s32 data_02139e64;
extern u8 *data_0213e2f4;
extern s32 data_02142390;
}

static inline s32 In(u8 *q, const Rc *rc) {
    u16 y  = *(u16 *) (q + 0x2c);
    u16 h  = rc->h;
    u16 w  = rc->w;
    u16 ry = rc->y;
    u16 rx = rc->x;
    u16 x  = *(u16 *) (q + 0x2a);
    if (x >= rx && x < rx + w && y >= ry && y < ry + h) {
        return 1;
    }
    return 0;
}

extern "C" void func_020ca4dc(Menu *m) {
    char buf[25];
    u8 i;
    s32 j;
    Entry *volatile it;
    Entry *volatile pos;
    Entry *volatile e;

    for (j = 0; j < 4; j++) {
        m->btn[j].a->flags &= ~1;
    }
    i = 0;
    func_02108100(buf, func_020521e0(0x7f7));
    if (data_02140084.size() != 0) {
        Entry *first = data_02140084.begin();
        it           = first;
        if ((u32) first != (u32) data_02140084.end()) {
            do {
                Entry *t = it;
                t->timer--;
                if (it->timer >= 0) {
                    ++it;
                } else {
                    func_020cbef8(data_021369ec);
                    pos = it;
                    it  = func_020cbf04(&data_02140084, pos, Alloc());
                }
            } while (it != data_02140084.end());
        }
        for (e = data_02140084.begin(); e != data_02140084.end() && i < 4; i++, ++e) {
            m->btn[i].b->flags |= 1;
            if (m->count != data_02140084.size()) {
                s32 y, x;
                s32 n = 0;
                func_0204630c(buf, 0, sizeof(buf));
                for (; n < e->len; n++) {
                    buf[n] = e->name[n];
                }
                buf[n] = 0;
                x      = data_02127818[i].x;
                y      = data_02127818[i].y;
                func_0203c7cc(0, (x - 5) / 8, (y - 5) / 8, 9, 3);
                func_020512c0(i * 0x2e + 0x29, x, y, buf, 0);
            }
            u8 *q = data_0213d81c;
            if (((u32) (q[0] << 27) >> 31) != 0 && In(q, &data_02127838[i])) {
                func_020c6e78();
                if (func_020c482c(5, e, 0) != 0) {
                    m->btn[i].a->flags |= 1;
                    m->btn[i].b->flags &= ~1;
                    func_020d5880(0x159);
                    m->state = 5;
                    func_02048090(data_02139e64, 0x1e, 1, m->state, 1, m->x38);
                    func_020d5880(0x159);
                    data_02142390 = 2;
                    func_020c3fd4(*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x424, 0xd, 0);
                    return;
                }
                func_02048090(data_02139e64, 0x2e, 0, 0, 0, 0);
                func_02048090(data_02139e64, 0x2d, 1, 0xa21, 0, 0);
            }
        }
        if (m->count != data_02140084.size()) {
            for (s32 k = i; k < 4; k++) {
                func_0203c7cc(0, (data_02127818[k].x - 5) / 8, (data_02127818[k].y - 5) / 8, 10, 3);
            }
            m->count = data_02140084.size();
        }
    } else if (m->count != 0) {
        m->count = 0;
        for (s32 k = 0; k < 4; k++) {
            func_0203c7cc(0, (data_02127818[k].x - 5) / 8, (data_02127818[k].y - 5) / 8, 10, 3);
        }
    }
    u8 *q = data_0213d81c;
    if (((u32) (q[0] << 27) >> 31) != 0 && In(q, &data_02127838[4])) {
        m->x44->flags |= 1;
        m->x48->flags &= ~1;
        func_020d5880(0x160);
        m->state = 0;
        func_02048090(data_02139e64, 0x1e, 1, 0, 0, m->x38);
        if (*(s32 *) (data_0213e2f4 + 0x4000 + 0x79c) == 0) {
            return;
        }
        func_020c718c();
        if (func_020c452c() == 0) {
            func_020c809c();
            while (func_020c452c() == 0) {
            }
        }
        func_020467cc(*(s32 *) (data_0213e2f4 + 0x4000 + 0x79c));
        *(s32 *) (data_0213e2f4 + 0x4000 + 0x79c) = 0;
        return;
    }
    func_020c3fd4(*(u8 **) (data_0213e2f4 + 0x4000 + 0x79c) + 0x424, 0xd, 0);
}
