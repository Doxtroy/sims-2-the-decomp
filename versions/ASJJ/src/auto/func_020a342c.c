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

void func_02046398(void *, s32, s32);
u8 *func_02051fe0(s32, u8 *);
void func_020a2ac4(u8, u8, u8 *, u8);
void func_020a2b80(u8, u8, u16 *, u8);
void func_020a2c3c(void);
void func_020a31fc(void);
void func_020bb91c(u8 *, s32, u8 *, s32, s32);
extern u16 data_02124b98[];
extern u8 data_02124bb8[][5];
extern u16 data_02124bec[];
extern u16 data_02124c0c[];
extern u16 data_02124c2c[];
extern u16 data_02124c4c[];
extern u16 data_02124c6c[];
extern u16 data_02124c8c[];
extern u16 data_02124cac[];
extern u16 data_02124ccc[];
extern u8 *data_0213df5c;
extern u8 *data_0213e214;
extern G *data_0213e218;

void func_020a342c(void) {
    u8 i;
    u8 j;
    u8 k;
    u8 n;
    u8 x;
    u8 *s;
    u8 x2;
    u8 *s2;
    s32 c;

    func_02046398(data_0213e214, 0, 0x1000);
    func_020a2c3c();
    func_020a31fc();
    for (i = 0; i < 8; i++) {
        for (j = 2; j < 8; j++) {
            func_020a2b80(i * 16, j * 16, data_02124b98, 1);
        }
    }
    func_020a2b80(data_0213e218->px, 0x10, data_02124bec, 2);
    func_020a2b80(data_0213e218->px, 0x10, data_02124c0c, 3);
    for (k = 0; k < 16; k++) {
        if (data_0213e218->e[k].act != 0) {
            if (data_0213e218->s78 > 0) {
                func_020a2b80(data_0213e218->e[k].x, data_0213e218->e[k].y, data_02124c6c, 3);
                func_020a2b80(data_0213e218->e[k].x, data_0213e218->e[k].y, data_02124c8c, 2);
            } else {
                func_020a2b80(data_0213e218->e[k].x, data_0213e218->e[k].y, data_02124c2c, 3);
                func_020a2b80(data_0213e218->e[k].x, data_0213e218->e[k].y, data_02124c4c, 2);
            }
        }
    }
    for (n = 0; n < data_0213e218->g70; n++) {
        func_020a2b80(data_0213e218->g6c, n * 8 + 0x60, data_02124cac, 2);
        func_020a2b80(data_0213e218->g6c, n * 8 + 0x60, data_02124ccc, 0);
    }
    s = func_02051fe0(data_0213e218->s74, data_0213e218->text);
    x = 2;
    for (c = *s; c != 0; c = *++s) {
        if (c >= '0' && c <= '9') {
            func_020a2ac4(x, 2, data_02124bb8[c - '0'], 2);
            x += 4;
        }
    }
    s2 = func_02051fe0(data_0213e218->s84, data_0213e218->text);
    x2 = 0x40;
    for (c = *s2; c != 0; c = *++s2) {
        if (c >= '0' && c <= '9') {
            func_020a2ac4(x2, 2, data_02124bb8[c - '0'], 2);
            x2 += 4;
        }
    }
    if (data_0213e218->s84 >= *(s32 *) (data_0213df5c + 0x469c)) {
        *(s32 *) (data_0213df5c + 0x469c) = data_0213e218->s84;
    }
    func_020bb91c(data_0213e218->obj + 0x1a4, 1, data_0213e214, 0x1000, 0);
}
