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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Sprite {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x50 - 0x8];
    Vec2 pos;
    void Show() {
        flags |= 1;
    }
    void Hide() {
        flags &= ~1;
    }
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 trig : 1;
    u8 b3 : 1;
    u8 on : 1;
    u8 off : 1;
    u8 b6 : 2;
    u8 pad1[0x29];
    u16 x;
    u16 y;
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

struct Game {
    u32 flags;
    u8 pad4[0x14];
    u8 inv[0x10];
    u16 items[6];
    u8 pad34[0x215c - 0x34];
    s32 count;
    u8 pad2160[0x2f60 - 0x2160];
    Money money;
    u8 pad2f70[0x47a0 - 0x2f70];
    u16 stock[2];
};

struct Def {
    u8 pad[0xe];
    s16 price;
};

struct Pt {
    s16 x;
    s16 y;
};

struct Shop {
    u8 pad0[0x24];
    Sprite *slots[6];
    s32 items[116];
    s32 old[2];
    Sprite *cursor;
    Sprite *prevOn;
    Sprite *prevOff;
    Sprite *nextOn;
    Sprite *nextOff;
    Sprite *buyOn;
    Sprite *buyOff;
    Sprite *exitOn;
    Sprite *exitOff;
    s8 prevTime;
    s8 nextTime;
    s8 buyTime;
    u8 pad23b;
    Sprite *bag[6];
    s32 sel;
    s32 mode;
    u8 redraw;
    u8 canBuy;
    u8 pad25e[2];
    s32 f260;
    u8 count;
    u8 pad265[3];
    s32 first;
    u8 kind;
    u8 hasPrev;
    u8 hasNext;
};

extern "C" {
extern Touch *data_0213d81c;
extern s32 data_02139e64;
extern Pt data_ov002_0214bf98[];
extern Game *data_0213e2f4;
void func_ov002_0214a768(Shop *, s32 *);
s32 func_020d5880(s32);
void func_02048090(s32, s32, s32, s32, s32, s32);
s32 func_0208af88(s32);
void func_02016708(Sprite *, s32);
Def *func_0208af58(s32);
void func_02083d50(void *, s32);
void func_020645f4(Game *, s32, s32);
void func_02083ce8(void *, s32);

void func_ov002_02149aa0(Shop *self) {
    s32 tx   = 1;
    s32 mode = self->mode;
    s32 sel  = self->sel;

    if (self->redraw != 0) {
        func_ov002_0214a768(self, &tx);
    }
    self->redraw = 0;
    if (self->kind == 0) {
        if (self->prevTime > 0) {
            self->prevTime--;
            if (self->prevTime == 0) {
                self->prevOn->Hide();
                self->prevOff->Show();
            }
        }
        if (self->nextTime > 0) {
            self->nextTime--;
            if (self->nextTime == 0) {
                self->nextOn->Hide();
                self->nextOff->Show();
            }
        }
    }
    if (self->buyTime > 0) {
        self->buyTime--;
        if (self->buyTime == 0) {
            self->buyOn->Hide();
            self->buyOff->Show();
        }
    }
    if (data_0213d81c->on) {
        s32 j;
        u16 x = data_0213d81c->x;
        u16 y = data_0213d81c->y;

        if (x > 0xdb && x < 0xfb && y > 3 && y < 0x23) {
            func_020d5880(0x160);
            func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
            self->exitOff->Hide();
            self->exitOn->Show();
            return;
        }
        if (self->kind == 0) {
            if (self->hasNext != 0 && x > 0x3d && x < 0x5d && y > 0x98 && y < 0xb8) {
                u8 i;
                func_020d5880(0x159);
                self->nextOff->Hide();
                self->nextOn->Show();
                self->nextTime = 6;
                self->redraw   = 1;
                self->first += 3;
                if (self->first > self->count - 3) {
                    self->first = (u8) (self->count - 3);
                }
                if (self->mode == 1) {
                    self->sel += 3;
                    if (self->sel >= self->count) {
                        self->sel = self->count - 1;
                    }
                    self->cursor->pos = self->slots[self->sel - self->first]->pos;
                }
                for (i = 0; i < 6; i++) {
                    if (i + self->first < self->count) {
                        func_02016708(self->slots[i], func_0208af88(self->items[i + self->first]));
                        self->slots[i]->Show();
                    } else {
                        self->slots[i]->Hide();
                    }
                }
            }
            if (self->hasPrev != 0 && x > 0x1d && x < 0x3d && y > 0x98 && y < 0xb8) {
                u8 i;
                func_020d5880(0x159);
                self->prevOff->Hide();
                self->prevOn->Show();
                self->prevTime = 6;
                self->redraw   = 1;
                self->first -= 3;
                if (self->first < 0) {
                    self->first = 0;
                }
                if (self->mode == 1) {
                    self->sel -= 3;
                    if (self->sel >= self->count || self->sel < 0) {
                        self->sel = 0;
                    }
                    self->cursor->pos = self->slots[self->sel - self->first]->pos;
                }
                for (i = 0; i < 6; i++) {
                    if (i + self->first < self->count) {
                        func_02016708(self->slots[i], func_0208af88(self->items[i + self->first]));
                        self->slots[i]->Show();
                    } else {
                        self->slots[i]->Hide();
                    }
                }
            }
        }
        if (self->canBuy != 0) {
            if (x > data_ov002_0214bf98[self->kind].x && x < data_ov002_0214bf98[self->kind].x + 0x20 &&
                y > data_ov002_0214bf98[self->kind].y && y < data_ov002_0214bf98[self->kind].y + 0x20 && self->mode == 1) {
                s32 cost;
                self->buyOff->Hide();
                self->buyOn->Show();
                self->buyTime = 6;
                self->redraw  = 1;
                cost          = func_0208af58(self->items[self->sel] - 0x3b)->price * 2;
                func_020d5880(0x15c);
                data_0213e2f4->money.Add(-cost);
                if (self->items[self->sel] != 0x139) {
                    s32 n = data_0213e2f4->count;
                    self->bag[n]->Show();
                    func_02083d50(data_0213e2f4->inv, self->items[self->sel] - 0x3b);
                    func_02016708(self->bag[n], func_0208af88(data_0213e2f4->items[n] + 0x3b));
                }
                for (j = 0; j < 2; j++) {
                    if (data_0213e2f4->stock[j] == self->items[self->sel]) {
                        if (self->items[self->sel] == 0x139) {
                            data_0213e2f4->flags |= 8;
                        }
                        if (self->items[self->sel] == 0x8d) {
                            func_020645f4(data_0213e2f4, 0x20, 0);
                        }
                        data_0213e2f4->stock[j] = 0;
                        self->items[self->sel]  = self->old[self->sel];
                        func_02016708(self->slots[self->sel], func_0208af88(self->items[self->sel]));
                    }
                }
            }
            if (x > data_ov002_0214bf98[self->kind].x && x < data_ov002_0214bf98[self->kind].x + 0x20 &&
                y > data_ov002_0214bf98[self->kind].y && y < data_ov002_0214bf98[self->kind].y + 0x20 && self->mode == 2) {
                if (data_0213e2f4->items[self->sel] == 0x4f || data_0213e2f4->items[self->sel] == 0x52 ||
                    data_0213e2f4->items[self->sel] == 0x50 || data_0213e2f4->items[self->sel] == 0x4e ||
                    data_0213e2f4->items[self->sel] == 0x4d || data_0213e2f4->items[self->sel] == 0x26 ||
                    data_0213e2f4->items[self->sel] == 0x24 || data_0213e2f4->items[self->sel] == 0x22 ||
                    data_0213e2f4->items[self->sel] == 0x51) {
                    func_020d5880(0x160);
                } else {
                    s32 price;
                    u8 i;
                    self->buyOff->Hide();
                    self->buyOn->Show();
                    self->buyTime = 6;
                    price         = func_0208af58(data_0213e2f4->items[self->sel])->price;
                    data_0213e2f4->money.Add(price);
                    self->redraw = 1;
                    func_02083ce8(data_0213e2f4->inv, self->sel);
                    for (i = 0; i < 6; i++) {
                        if (i < data_0213e2f4->count) {
                            func_02016708(self->bag[i], func_0208af88(data_0213e2f4->items[i] + 0x3b));
                        } else {
                            self->bag[i]->Hide();
                        }
                    }
                }
            }
        } else {
            if (x > data_ov002_0214bf98[self->kind].x && x < data_ov002_0214bf98[self->kind].x + 0x20 &&
                y > data_ov002_0214bf98[self->kind].y && y < data_ov002_0214bf98[self->kind].y + 0x20) {
                func_020d5880(0x171);
            }
        }
        {
            s32 found = 0;
            s32 i;
            u8 k;
            s32 n = self->count;
            if (n > 6) {
                n = 6;
            }
            for (i = 0; i < n; i++) {
                if (i + self->first < self->count) {
                    if (Fx32(x << 12) >= self->slots[i]->pos.x - Fx32(0x10000) &&
                        Fx32(x << 12) <= self->slots[i]->pos.x + Fx32(0x10000) &&
                        Fx32(y << 12) >= self->slots[i]->pos.y - Fx32(0x10000) &&
                        Fx32(y << 12) <= self->slots[i]->pos.y + Fx32(0x10000)) {
                        func_020d5880(0x161);
                        self->sel  = i + self->first;
                        self->mode = 1;
                        self->cursor->Show();
                        self->cursor->pos = self->slots[i]->pos;
                        found             = 1;
                        break;
                    }
                }
            }
            for (k = 0; k < data_0213e2f4->count; k++) {
                if (Fx32(x << 12) >= self->bag[k]->pos.x - Fx32(0x10000) &&
                    Fx32(x << 12) <= self->bag[k]->pos.x + Fx32(0x10000) &&
                    Fx32(y << 12) >= self->bag[k]->pos.y - Fx32(0x10000) &&
                    Fx32(y << 12) <= self->bag[k]->pos.y + Fx32(0x10000)) {
                    func_020d5880(0x161);
                    self->sel  = k;
                    self->mode = 2;
                    self->cursor->Show();
                    self->cursor->pos = self->bag[k]->pos;
                    found             = 1;
                    break;
                }
            }
            if (found == 0 && self->mode == 2) {
                if (data_0213e2f4->count > 0) {
                    if (self->sel >= data_0213e2f4->count) {
                        self->sel         = data_0213e2f4->count - 1;
                        self->cursor->pos = self->bag[self->sel]->pos;
                    }
                } else {
                    self->sel         = self->first;
                    self->mode        = 1;
                    self->cursor->pos = self->slots[0]->pos;
                }
            }
        }
    }
    if (mode == self->mode && sel == self->sel) {
        return;
    }
    self->redraw = 1;
}
}
