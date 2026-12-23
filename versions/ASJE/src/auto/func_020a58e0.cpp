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

struct Sprite {
    u8 pad0[0x54];
    Fx32 y; /* 0x54 */
};

struct SpriteSet {
    Sprite **list;
};

struct Creator {
    u8 pad0[8];
    s32 mode; /* 0x8 */
    u8 padc[0x18];
    SpriteSet *sprites; /* 0x24 */
    u8 pad28[0x8ba];
    u8 f8e2;
    u8 f8e3[3];
    u8 pad8e6;
    u8 f8e7;
    u8 pad8e8[2];
    u8 f8ea;
    u8 f8eb;
    u8 f8ec;
    u8 f8ed;
    u8 pad8ee[0x54];
    u8 f942;
    u8 pad943;
    u8 f944;
    u8 pad945[0xfb];
    u32 fa40;
    u32 fa44;
    u32 fa48;
    u8 pada4c[6];
    u8 fa52;
    u8 pada53[2];
    u8 fa55;
    u8 pada56;
    u8 fa57;
    u8 fa58;
    u8 pada59[7];
    u8 fa60[3];
};

extern "C" {
void func_020165bc(Sprite *, u8);
void func_02049a88(Sprite *, s32);
}

static inline Fx32 IntToFx(s32 x) {
    return Fx32(x << 12);
}

extern "C" void func_020a58e0(Creator *o) {
    s32 i;
    u32 on;
    u32 hidden;
    s32 j;
    s32 tab;
    s32 sel;
    u8 n;

    hidden = 0;

    switch (o->mode) {
        case 0:
            if (o->fa55 == 1 || o->fa55 == 2 || o->fa55 == 10) {
                hidden = 0x7c;
            } else if (o->fa55 == 5) {
                hidden = ~0x40;
            }
            break;
        case 1:
            hidden = ~0x17;
            if (o->fa55 == 1 || o->fa55 == 2 || o->fa55 == 10) {
                hidden |= 0x3c;
            }
            break;
    }
    o->fa40 &= ~o->fa48;
    o->fa48 = 0;
    o->fa44 |= o->fa40;
    on = o->fa40;
    if (o->fa52 & 4) {
        on |= 0x80;
        on |= o->f942 << 12;
        if (o->f944 != 2) {
            on |= 0x100000 << o->f944;
        }
    }
    if (o->fa55 == 5) {
        on |= 0x40;
    }
    if (o->fa55 == 2) {
        on |= 3;
    }
    if (o->fa55 == 1) {
        on |= 1;
    }
    if (o->fa55 == 8 || o->fa55 == 9) {
        on |= 0x10;
    }
    on |= 1 << (o->f8ed + 0x14);
    sel = o->fa57;
    if (sel != 0x27 && o->fa58 == sel) {
        on |= 1 << sel;
        if (sel == 1) {
            on |= 1;
        }
    }
    tab = 0;
    switch (o->f8e7) {
        case 0:
            break;
        case 1:
            tab = 0;
            break;
        case 2:
            tab = 1;
            break;
        case 3:
            tab = 2;
            break;
        case 4:
            break;
        case 5:
            tab = 3;
            break;
    }
    on |= 1 << (tab + 0x16);
    on &= ~hidden;
    for (i = 0; i < 0x1a; i++) {
        if (i != 8 && i != 9) {
            if (on & (1 << i)) {
                func_020165bc(o->sprites->list[i], 1);
            } else {
                func_020165bc(o->sprites->list[i], 0);
            }
        }
        if (hidden & (1 << i)) {
            func_02049a88(o->sprites->list[i], 7);
        } else if (i >= 0xc && i <= 0x13 && !(o->f8e2 & (1 << (i - 0xc)))) {
            func_02049a88(o->sprites->list[i], 6);
        } else {
            func_02049a88(o->sprites->list[i], 5);
        }
    }
    for (j = 0x1a; j < 0x27; j++) {
        func_020165bc(o->sprites->list[j], 0);
    }
    for (j = 0; j < 3; j++) {
        n = o->fa60[j];
        if (n == 0xd) {
            n = o->f8e3[j];
        }
        if (n != 0xd) {
            func_020165bc(o->sprites->list[n + 0x1a], 1);
        }
    }
    o->sprites->list[8]->y = IntToFx((0x1a - o->f8ea) * 0x38 / 28 + 0x29);
    o->sprites->list[9]->y = IntToFx((0x1a - o->f8eb) * 0x38 / 28 + 0x29);
    func_020165bc(o->sprites->list[0x27], o->f8ec % 10 + 1);
    if (o->f8ec >= 10) {
        func_020165bc(o->sprites->list[0x28], o->f8ec / 10 % 10 + 1);
    } else {
        func_020165bc(o->sprites->list[0x28], 0);
    }
    if (o->f8ec >= 100) {
        func_020165bc(o->sprites->list[0x29], o->f8ec / 100 % 10 + 1);
    } else {
        func_020165bc(o->sprites->list[0x29], 0);
    }
}
