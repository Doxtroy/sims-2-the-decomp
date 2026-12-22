/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s16 x;
    s16 y;
    u8 act;
    u8 pad;
} Ent;

typedef struct {
    u8 *obj;
    s16 px;
    s16 pv;
    s16 cnt;
    Ent e[16];
    s16 pad6a;
    s16 g6c;
    s16 g6e;
    s16 g70;
    s32 s74;
    s32 s78;
    s32 s7c;
    s32 s80;
    s32 s84;
    u8 text[0x10];
    u8 f98;
} G;

void func_0204630c(void *, s32, s32);
u8 *func_02051d18(s32, u8 *);
void func_020a2bec(u8, u8, u8 *, u8);
void func_020a2ca8(u8, u8, u16 *, u8);
void func_020a2d64(void);
void func_020a3324(void);
void func_020bbd20(u8 *, s32, u8 *, s32, s32);
extern u16 data_02124f30[];
extern u8 data_02124f50[][5];
extern u16 data_02124f84[];
extern u16 data_02124fa4[];
extern u16 data_02124fc4[];
extern u16 data_02124fe4[];
extern u16 data_02125004[];
extern u16 data_02125024[];
extern u16 data_02125044[];
extern u16 data_02125064[];
extern u8 *data_0213e2f4;
extern u8 *data_0213e5ac;
extern G *data_0213e5b0;

void func_020a3554(void) {
    u8 i;
    u8 j;
    u8 k;
    u8 n;
    u8 x;
    u8 *s;
    u8 x2;
    u8 *s2;
    s32 c;

    func_0204630c(data_0213e5ac, 0, 0x1000);
    func_020a2d64();
    func_020a3324();
    for (i = 0; i < 8; i++) {
        for (j = 2; j < 8; j++) {
            func_020a2ca8(i * 16, j * 16, data_02124f30, 1);
        }
    }
    func_020a2ca8(data_0213e5b0->px, 0x10, data_02124f84, 2);
    func_020a2ca8(data_0213e5b0->px, 0x10, data_02124fa4, 3);
    for (k = 0; k < 16; k++) {
        if (data_0213e5b0->e[k].act != 0) {
            if (data_0213e5b0->s78 > 0) {
                func_020a2ca8(data_0213e5b0->e[k].x, data_0213e5b0->e[k].y, data_02125004, 3);
                func_020a2ca8(data_0213e5b0->e[k].x, data_0213e5b0->e[k].y, data_02125024, 2);
            } else {
                func_020a2ca8(data_0213e5b0->e[k].x, data_0213e5b0->e[k].y, data_02124fc4, 3);
                func_020a2ca8(data_0213e5b0->e[k].x, data_0213e5b0->e[k].y, data_02124fe4, 2);
            }
        }
    }
    for (n = 0; n < data_0213e5b0->g70; n++) {
        func_020a2ca8(data_0213e5b0->g6c, n * 8 + 0x60, data_02125044, 2);
        func_020a2ca8(data_0213e5b0->g6c, n * 8 + 0x60, data_02125064, 0);
    }
    s = func_02051d18(data_0213e5b0->s74, data_0213e5b0->text);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020a2bec(x, 2, data_02124f50[c - '0'], 2);
            x += 4;
        }
    }
    s2 = func_02051d18(data_0213e5b0->s84, data_0213e5b0->text);
    x2 = 0x40;
    for (c = *s2; c != 0; c = *++s2) {
        if (c >= '0' && c <= '9') {
            func_020a2bec(x2, 2, data_02124f50[c - '0'], 2);
            x2 += 4;
        }
    }
    if (data_0213e5b0->s84 >= *(s32 *) (data_0213e2f4 + 0x4694)) {
        *(s32 *) (data_0213e2f4 + 0x4694) = data_0213e5b0->s84;
    }
    func_020bbd20(data_0213e5b0->obj + 0x1a4, 1, data_0213e5ac, 0x1000, 0);
}
