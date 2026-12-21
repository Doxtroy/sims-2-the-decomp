/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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
    u32 y;
    s32 h;
    u8 flag;
} Ent;

typedef struct {
    u16 pri : 2;
    u16 chr : 4;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

extern u8 *data_0213e434;
void func_0203c844(s32, s32, s32, s32, s32);
u16 *func_0203b9a8(s32);
s32 func_02077668(u8 *, s32);
u8 *func_02052258(s32);
void func_02061dec(void *a, void *b);
void func_02061d74(void *a, void *b);
void func_02050af0(u8 *, s32);
u8 *func_020d9320(E *, u8 *, u8 *);
u16 *func_0208afd0(s32);
void func_02051980(u8 *, u8 *);
s32 func_02051424(s32, s32, s32, s32, u8 **, s32, s32 *);

void func_0206e8d4(u8 *o, s32 idx) {
    u8 buf[0x40];
    E loc;
    Ent *e;
    u8 *src;
    u8 *str;
    s32 lim;
    u32 n;
    u32 row;
    u32 y;

    e   = (Ent *) (o + 0x18) + idx;
    n   = e->y;
    row = n & 0xF;
    lim = 0x7FFFFFFF;
    func_0203c844(3, 0, row * 2, 0x14, 2);
    func_0203b9a8(((BgCnt *) (o + 0x504))->scr)[row * 64] = **(u16 **) (o + 0x508) + *(s32 *) (o + 0x524);
    if (e->flag != 0) {
        str = func_02052258(func_02077668(data_0213e434 + 0x2F78, e->id));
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
        func_02050af0(func_02052258(loc.h30 + 0x143), 0);
        func_02050af0(func_02052258(loc.h32 + 0x43), 1);
        func_02050af0(func_020d9320(&loc, buf, func_02052258(0xB4)), 2);
        if (loc.h3c < 0x14B) {
            func_02050af0(func_02052258(func_0208afd0(loc.h3c)[4]), 3);
        }
        func_02051980(func_02052258(loc.x48), o + 0x534);
        str = o + 0x534;
    }
    y = n << 4;
    func_02051424(*(s32 *) (o + 0x51C) + row * 0x28 + 2, 8, y & 0xFF, 0x98, &str, 0, &lim);
    while (*str != 0) {
        n++;
        row = n & 0xF;
        y += 0x10;
        func_0203c844(3, 0, row * 2, 0x14, 2);
        func_02051424(*(s32 *) (o + 0x51C) + row * 0x28 + 2, 8, y & 0xFF, 0x98, &str, 0, &lim);
    }
}
