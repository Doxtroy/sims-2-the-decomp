/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    s32 w[9];
} B36;
typedef struct {
    s32 a;
    s32 b;
    B36 c;
    s32 x2c;
    u16 h30;
    u16 h32;
    u8 b34;
    u8 b35;
    u8 b36;
    s32 x38;
    u16 h3c;
    s32 x40;
    u8 b44;
    s32 x48;
} E;

typedef struct {
    s32 id;
    s32 y;
    s32 h;
    u8 flag;
} Ent;

typedef struct {
    u8 pad0[4];
    u32 flags;
} Spr;

typedef struct {
    u8 pad[0x24];
    u8 f24;
} Sub;

extern u8 *data_0213e434;
extern u8 data_0211fb6c[];
void func_0203cc08(s32, s32);
BgCnt func_0203d130(s32);
u16 *func_0203b9a8(s32);
s32 func_0208b000(s32);
void func_02016708(Spr *, s32);
void func_02061dec(void *a, void *b);
void func_02061d74(void *a, void *b);
s32 func_0208afe8(s32);

void func_0206e6e4(u8 *o) {
    BgCnt cnt;
    E loc;
    Ent *e;
    u16 *map;
    u16 *row;
    u16 *q;
    s32 y;
    s32 n;
    u8 *src;

    func_0203cc08(1, 0);
    (*(Spr **) (o + 0x4F4))->flags &= ~1;
    if (*(s32 *) (o + 0x514) < 0) {
        return;
    }
    e   = (Ent *) (o + 0x18) + *(s32 *) (o + 0x514);
    cnt = func_0203d130(1);
    map = func_0203b9a8(cnt.scr);
    for (y = e->y; y < e->y + e->h; y++) {
        row = map + (y & 0xF) * 64;
        q   = row + 32;
        n   = 20;
        while (n--) {
            *row++ = 0x3001;
            *q++   = 0x3001;
        }
    }
    if (e->flag != 0) {
        u8 *g  = data_0213e434;
        Sub *s = (Sub *) (g + 0x2F78);
        func_02016708(*(Spr **) (o + 0x4F4), func_0208b000(*(s32 *) (data_0211fb6c + g[0x2F78] * 0x114 + s->f24 * 8)));
    } else {
        src = data_0213e434 + 0x2BE8 + (e->id & 0xFF) * 0x4C;
        func_02061dec(&loc.a, src);
        func_02061dec(&loc.b, src + 4);
        func_02061d74(&loc.c, src + 8);
        loc.x2c = *(s32 *) (src + 0x2c);
        loc.h30 = *(u16 *) (src + 0x30);
        loc.h32 = *(u16 *) (src + 0x32);
        loc.b34 = src[0x34];
        loc.b35 = src[0x35];
        loc.b36 = src[0x36];
        loc.x38 = *(s32 *) (src + 0x38);
        loc.h3c = *(u16 *) (src + 0x3c);
        loc.x40 = *(s32 *) (src + 0x40);
        loc.b44 = src[0x44];
        loc.x48 = *(s32 *) (src + 0x48);
        func_02016708(*(Spr **) (o + 0x4F4), func_0208afe8(loc.h30));
    }
    (*(Spr **) (o + 0x4F4))->flags |= 1;
}
