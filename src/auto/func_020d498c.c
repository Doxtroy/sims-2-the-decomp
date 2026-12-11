/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 p0[8];
    u8 f8;
    u8 p9[0x21 - 9];
    u8 a : 2;
    u8 b : 2;
    u8 c : 2;
    u8 p22[2];
} Ent;

typedef struct {
    u8 p0[0xa];
    u8 fa;
    u8 pb[0x11 - 0xb];
    u8 x : 2;
    u8 y : 2;
    u16 f12;
    u8 p14[0x20 - 0x14];
} Chan;

typedef struct {
    u8 p0[0x24];
    u16 f24;
    u8 p26;
    u8 b27;
    u8 b28;
    u8 b29;
    u8 p2a[5];
    u8 b2f;
    u8 p30[0xb];
    u8 b3b;
    Ent ent[64];
    Chan chan[32];
} G;

typedef struct {
    s32 cb;
    u8 *base;
    G *arr[3];
    u32 used;
    u32 size;
} Pool;

extern G *data_021424d4;
extern Pool data_021424d8;
extern u8 data_02142848[];
extern s32 data_027e0004;
extern s32 data_021397ec;

void func_020d43ec(s32);
void func_020d4884(s32);
void *func_020465f8(s32 size, s32 a, s32 b);
void func_020fcffc(void);
s32 func_0210415c(void);
void func_020fcfe4(void);
void func_0203e3a0(void);
void func_02046384(void *p, s32 v, s32 n);
void func_020d38f4(u16 id, s32 useHeap);
void func_020d8828(s32);
void func_020d8948(s32);
void func_020d3f48(u8);
void func_020d423c(s32, s8, u32);

static inline void InitEnt(u8 i) {
    if (i != 0xff) {
        Ent *e = &data_021424d4->ent[i];
        func_02046384(e, 0, 0x24);
        e->f8 = 0xff;
        e->a  = 0;
        e->b  = 0;
        e->c  = 0;
    }
}

static inline void InitChan(u8 i) {
    if (i != 0xff) {
        Chan *c = &data_021424d4->chan[i];
        func_02046384(c, 0, 0x20);
        c->fa  = 0xff;
        c->y   = 0;
        c->f12 = 0x400;
    }
}

void func_020d498c(s32 arg0, u16 arg1, u32 arg2) {
    s32 flag;
    s32 i;
    s32 t;

    flag = 0;
    if (arg0 != 0) {
        arg2 |= 4;
    }
    if (arg2 & 4) {
        flag = 1;
    }
    switch (arg0) {
        case 0:
            func_020d43ec(0);
            func_020d43ec(1);
            break;
        case 1:
            func_020d43ec(1);
            func_020d4884(0);
            break;
        case 2:
            func_020d43ec(2);
            break;
    }
    if (flag) {
        data_021424d8.arr[arg0] = func_020465f8(0x103c, 3, 4);
        if (data_021424d8.arr[arg0] == NULL && (data_027e0004 & 0x40000000)) {
            func_020fcffc();
            t = func_0210415c();
            func_020fcfe4();
            if (t != data_021397ec) {
                func_0203e3a0();
                for (;;) {
                }
            }
        }
    } else {
        data_021424d8.arr[arg0] = (G *) (data_021424d8.base + data_021424d8.used);
        data_021424d8.used += 0x103c;
        if (data_021424d8.used >= data_021424d8.size && (data_027e0004 & 0x40000000)) {
            func_020fcffc();
            t = func_0210415c();
            func_020fcfe4();
            if (t != data_021397ec) {
                func_0203e3a0();
                for (;;) {
                }
            }
        }
    }
    data_021424d4      = data_021424d8.arr[arg0];
    data_021424d4->b3b = arg0;
    for (i = 0; i < 64; i++) {
        InitEnt(i);
    }
    for (i = 0; i < 32; i++) {
        InitChan(i);
    }
    func_020d38f4(arg1, flag);
    data_021424d4->b29 = arg2;
    data_021424d4->b2f |= 0x80;
    if (arg0 == 0) {
        if (data_021424d4->b27) {
            func_020d8828(data_021424d4->b27);
        } else {
            func_020d8828(data_02142848[0x11]);
        }
        if (data_021424d4->f24) {
            func_020d8948(data_021424d4->f24);
        } else {
            func_020d8948(0x8000);
        }
    }
    func_020d3f48(data_021424d4->b3b);
    func_020d423c(data_021424d4->b3b, 0, 0);
    data_021424d4->b28 = 1;
}
