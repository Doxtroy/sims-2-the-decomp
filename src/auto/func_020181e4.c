/* compiler: 1.2/sp2p3 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef struct {
    u8 pad0[0x10];
    u32 rsv : 13;
    u32 bank : 1;
    u32 rsv2 : 16;
    u32 mode : 2;
    u8 pad14[4];
    u16 w;
    u16 h;
    u16 cols;
    u8 pad1e[0x44 - 0x1e];
    u16 size;
    u16 base;
} Obj;
extern s32 data_027e0000;
s32 func_020518a4(void *);
s32 func_0205186c(void *);
void func_0204ffc8(u16, u16, u8);
void func_02016878(Obj *, s32);
s32 func_020465f8(s32, s32, s32);
s32 func_02046548(s32, s32, s32);
void func_02050598(void);
void func_02051b1c(s32, s32, s32);
void func_02051424(s32, s32, s32, s32, void *, s32, s32 *);
void func_0204625c(s32, s32, s32, s32, s32);
void func_02050500(void);
void func_0204649c(s32);
void func_020181e4(Obj *o, void **args) {
    s32 lim;
    void *s;
    u16 w;
    u16 h;
    s32 cols;
    u16 n;
    s32 a;
    s32 b;
    s32 src;
    s32 dst;
    s32 i;
    s32 j;
    lim     = 0x7fffffff;
    s       = *args;
    w       = func_020518a4(s);
    h       = func_0205186c(s);
    o->w    = (w < 0xf0) ? (w) : (0xf0);
    o->h    = (h < 0x10) ? (h) : (0x10);
    cols    = (w + 31) / 32;
    o->cols = cols;
    n       = (((u16) (cols * 4)) * ((u16) (h = (h + 7) / 8))) * 64;
    if (n != o->size) {
        if (o->size != 0) {
            func_0204ffc8(o->base, o->size, o->bank);
        }
        o->size = n;
        func_02016878(o, 0);
    }
    a = func_020465f8(0x78, 3, 4);
    b = func_02046548((o->bank + 1) * 0x780, 3, 4);
    func_02050598();
    func_02051b1c(a, b, o->bank);
    func_02051424(0, 0, 0, 0xf0, args, 0, &lim);
    if (o->h <= 8) {
        o->mode = 1;
        func_0204625c(3, b, ((data_027e0000 << 21) + 0x6400000) + (o->base << 5), o->cols << 7, 0x10);
    } else {
        o->mode = 2;
        src     = b;
        dst     = o->base;
        dst     = ((data_027e0000 << 21) + 0x6400000) + (dst << 5);
        for (i = 0; i < o->cols; i++) {
            for (j = 4; j > 0; j--) {
                func_0204625c(3, src, dst, 0x20, 0x10);
                func_0204625c(3, src + 0x20, dst + 0x80, 0x20, 0x10);
                src += 0x40;
                dst += 0x20;
            }

            dst += 0x80;
        }
    }
    func_02050500();
    func_0204649c(b);
    func_0204649c(a);
}
