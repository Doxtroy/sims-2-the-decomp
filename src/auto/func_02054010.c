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
    u8 buf[32][48];
    s32 n;
    u8 a;
    u8 b;
} Grid;

typedef struct {
    u8 pad[0x301];
    u8 pal;
} Src;

typedef struct {
    u8 pad[0xc];
    Src *src;
    u8 pad2[0x2c - 0x10];
    s32 f2c;
} Obj;

extern BgCnt data_02131a38;
extern void func_020b3854(Grid *g, Src *s);
extern void func_0203cfb0(s32);
extern void func_0203d208(s32, BgCnt);
extern void func_0203cc08(s32, s32);
extern void func_0203f220(s32, s32, s32, s32);
extern void func_0203c9f4(s32, u16, u16);
extern s32 func_0203b9a8(s32);

void func_02054010(Obj *o) {
    BgCnt cnt;
    Src *src;
    Grid g;
    u32 i, j;
    s32 k, y, x;
    u16 *dst;

    cnt = data_02131a38;
    src = o->src;
    g.b = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 48; j++) {
            g.buf[i][j] = 1;
        }
    }
    g.n = 4;
    func_020b3854(&g, src);
    func_0203cfb0(1);
    func_0203d208(3, cnt);
    func_0203cc08(3, 0);
    func_0203f220(0x178c, src->pal << 5, 0, 0x10);
    for (k = 0; k < 16; k++) {
        func_0203c9f4(3, k, k);
    }
    for (y = 0; y < 32; y++) {
        dst = (u16 *) func_0203b9a8(cnt.scr) + y * 64 / 2;
        for (x = 0; x < 48; x += 2) {
            *dst++ = g.buf[y][x] | (g.buf[y][(u32) (x + 1)] << 8);
        }
    }
    o->f2c = 0;
}
