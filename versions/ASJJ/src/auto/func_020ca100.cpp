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
char *func_020524a8(s32);
int func_02107d28(char *, const char *, ...);
void func_020cbb20(const char *, ...);
Entry *func_020cbb2c(EntryVec *, Entry *, Alloc);
void func_02046398(void *, s32, u32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_0205134c(s32, s32, s32, char *, s32);
void func_020c6a28(void);
s32 func_020c43dc(s32, void *, s32);
void func_020d54a8(s32);
void func_0204811c(s32, s32, s32, s32, s32, s32);
void func_020c3b84(void *, s32, s32);
void func_020c6d3c(void);
s32 func_020c40dc(void);
s32 func_020c7c4c(void);
void func_02046858(s32);

extern EntryVec data_0213fcec;
extern const char data_02136618[];
extern const Pos data_02127480[];
extern const Rc data_021274a0[];
extern u8 *data_0213d43c;
extern s32 data_02139a84;
extern u8 *data_0213df5c;
extern s32 data_02141ff0;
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

extern "C" void func_020ca100(Menu *m) {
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
    func_02107d28(buf, func_020524a8(0x7f7));
    if (data_0213fcec.size() != 0) {
        Entry *first = data_0213fcec.begin();
        it           = first;
        if ((u32) first != (u32) data_0213fcec.end()) {
            do {
                Entry *t = it;
                t->timer--;
                if (it->timer >= 0) {
                    ++it;
                } else {
                    func_020cbb20(data_02136618);
                    pos = it;
                    it  = func_020cbb2c(&data_0213fcec, pos, Alloc());
                }
            } while (it != data_0213fcec.end());
        }
        for (e = data_0213fcec.begin(); e != data_0213fcec.end() && i < 4; i++, ++e) {
            m->btn[i].b->flags |= 1;
            if (m->count != data_0213fcec.size()) {
                s32 y, x;
                s32 n = 0;
                func_02046398(buf, 0, sizeof(buf));
                for (; n < e->len; n++) {
                    buf[n] = e->name[n];
                }
                buf[n] = 0;
                x      = data_02127480[i].x;
                y      = data_02127480[i].y;
                func_0203c878(0, (x - 5) / 8, (y - 5) / 8, 9, 3);
                func_0205134c(i * 0x2e + 0x29, x, y, buf, 0);
            }
            u8 *q = data_0213d43c;
            if (((u32) (q[0] << 27) >> 31) != 0 && In(q, &data_021274a0[i])) {
                func_020c6a28();
                if (func_020c43dc(5, e, 0) != 0) {
                    m->btn[i].a->flags |= 1;
                    m->btn[i].b->flags &= ~1;
                    func_020d54a8(0x159);
                    m->state = 5;
                    func_0204811c(data_02139a84, 0x1e, 1, m->state, 1, m->x38);
                    func_020d54a8(0x159);
                    data_02141ff0 = 2;
                    func_020c3b84(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x424, 0xd, 0);
                    return;
                }
                func_0204811c(data_02139a84, 0x2e, 0, 0, 0, 0);
                func_0204811c(data_02139a84, 0x2d, 1, 0xa21, 0, 0);
            }
        }
        if (m->count != data_0213fcec.size()) {
            for (s32 k = i; k < 4; k++) {
                func_0203c878(0, (data_02127480[k].x - 5) / 8, (data_02127480[k].y - 5) / 8, 10, 3);
            }
            m->count = data_0213fcec.size();
        }
    } else if (m->count != 0) {
        m->count = 0;
        for (s32 k = 0; k < 4; k++) {
            func_0203c878(0, (data_02127480[k].x - 5) / 8, (data_02127480[k].y - 5) / 8, 10, 3);
        }
    }
    u8 *q = data_0213d43c;
    if (((u32) (q[0] << 27) >> 31) != 0 && In(q, &data_021274a0[4])) {
        m->x44->flags |= 1;
        m->x48->flags &= ~1;
        func_020d54a8(0x160);
        m->state = 0;
        func_0204811c(data_02139a84, 0x1e, 1, 0, 0, m->x38);
        if (*(s32 *) (data_0213df5c + 0x4000 + 0x7a4) == 0) {
            return;
        }
        func_020c6d3c();
        if (func_020c40dc() == 0) {
            func_020c7c4c();
            while (func_020c40dc() == 0) {
            }
        }
        func_02046858(*(s32 *) (data_0213df5c + 0x4000 + 0x7a4));
        *(s32 *) (data_0213df5c + 0x4000 + 0x7a4) = 0;
        return;
    }
    func_020c3b84(*(u8 **) (data_0213df5c + 0x4000 + 0x7a4) + 0x424, 0xd, 0);
}
