/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_027e0000;
extern u8 *data_0213d43c;
extern u16 *data_0213996c;

typedef struct {
    u8 pad0[0x8];
    s32 state;
    s32 result;
    s32 mode;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    s32 f20;
    u8 pad24[0x544 - 0x24];
    s32 h;
    s32 y;
    u8 pad54c[0x550 - 0x54c];
    s32 w;
    s32 sel;
    u16 tiles[32][32];
    u8 padd58[0xd88 - 0xd58];
    s32 choice;
    u8 active;
    u8 hit;
    u8 pressed;
    u8 started;
    u8 padd90[0xd98 - 0xd90];
    s32 screen;
} O;

void func_02057af4(O *o, u16 *t, s32 k);
void func_020d54a8(s32 se);

static inline s32 ButtonCol(O *o, s32 i) {
    s32 col;
    if (o->mode == 2) {
        if (i == 0) {
            col = (o->w >> 5) - 1;
        } else {
            col = (o->w >> 5) * 3 - 2;
        }
    } else {
        col = (o->w >> 4) - 1;
    }
    return col;
}

static inline s32 ButtonX(O *o, s32 i) {
    return 0x80 - (o->w >> 1) + ButtonCol(o, i) * 8;
}

static inline u16 *Screen(O *o) {
    return (u16 *) (data_027e0000 * 0x200000 + 0x6000000 + o->screen * 0x800);
}

static inline void PlaySe(O *o) {
    if (o->result == 0) {
        func_020d54a8(0x160);
    } else if (o->result == 1) {
        func_020d54a8(0x159);
    }
}

void func_020574d8(O *o) {
    u8 *tp = data_0213d43c;
    if (((u32) (*tp << 29) >> 31) != 0 && o->pressed == 0) {
        s32 tx = *(u16 *) (tp + 0x2a);
        s32 ty = *(u16 *) (tp + 0x2c);
        s32 x;
        s32 y;
        if (o->active) {
            if (o->choice >= 0) {
                x = ButtonX(o, o->choice);
                y = o->sel * 8;
                y = o->h + y;
                if (tx >= x && tx < x + 24 && ty >= y && ty < y + 24) {
                    func_02057af4(o, Screen(o), o->choice);
                    o->hit = 1;
                } else {
                    func_02057af4(o, Screen(o), 3);
                    o->hit = 0;
                }
            }
        } else {
            if (o->mode == 2) {
                x = ButtonX(o, 0);
                y = o->sel;
                y = o->h + y * 8;
                if (tx >= x && tx < x + 24 && ty >= y && ty < y + 24) {
                    o->choice = 0;
                } else {
                    x = ButtonX(o, 1);
                    y = o->sel;
                    y = o->h + y * 8;
                    if (tx >= x && tx < x + 24 && ty >= y && ty < y + 24) {
                        o->choice = 1;
                    } else {
                        o->choice = -1;
                    }
                }
            } else {
                x = ButtonX(o, o->mode);
                y = o->sel * 8;
                y = o->h + y;
                if (tx >= x && tx < x + 24 && ty >= y && ty < y + 24) {
                    o->choice = o->mode;
                } else {
                    o->choice = -1;
                }
            }
            func_02057af4(o, Screen(o), o->choice);
            o->active = 1;
            o->hit    = o->choice >= 0;
        }
    } else if (o->active) {
        if (o->hit) {
            o->state  = 3;
            o->f1c    = 0;
            o->f20    = 8;
            o->result = o->choice;
            PlaySe(o);
        }
        o->active = 0;
        func_02057af4(o, Screen(o), 3);
    }
    if (o->active) {
        return;
    }
    if (o->state == 3) {
        return;
    }
    if (o->started == 0) {
        if (data_0213996c[1] & 1) {
            return;
        }
        if (data_0213996c[1] & 2) {
            return;
        }
    }
    if (o->started == 0) {
        o->started = 1;
        o->pressed = 0;
    }
    if ((data_0213996c[3] & 8) && o->mode < 2) {
        o->state  = 3;
        o->f1c    = 0;
        o->f20    = 8;
        o->result = o->mode;
        return;
    }
    if ((data_0213996c[1] & 1) || (data_0213996c[1] & 2)) {
        o->pressed = 1;
        if (o->mode == 2) {
            o->result = (data_0213996c[1] & 1) != 0;
        } else {
            o->result = o->mode;
        }
        func_02057af4(o, Screen(o), o->result);
    }
    if (o->pressed == 0) {
        return;
    }
    if (data_0213996c[1] & 1) {
        return;
    }
    if (data_0213996c[1] & 2) {
        return;
    }
    o->state = 3;
    o->f1c   = 0;
    o->f20   = 8;
    func_02057af4(o, Screen(o), 3);
    PlaySe(o);
}
