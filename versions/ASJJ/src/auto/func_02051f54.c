/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 cnt;
    void *p4;
    u8 b8;
    u8 pad9;
    u16 a;
    u16 c;
    u8 e;
    u8 padf;
    void *p10;
    void *p14;
    void *p18;
    void *p1c;
} Sub;

typedef struct {
    Sub s[2];
} Ent;

typedef struct {
    s32 cur;
    u8 pad4[4];
    Sub *a;
    Sub *b;
    s32 x;
    s32 z;
    s32 y;
    s32 n;
    u8 pad20[0x10];
    s32 mode;
    u8 pad34[0x10];
} G;

typedef struct {
    u16 id, b, c, d;
} FontId;

extern G data_0213d698[2];
extern Ent data_0213d8a8[9];
extern FontId data_0211e2c0[];
extern FontId data_0211e278[];
void func_02046398(void *, s32, s32);

/* Resets the font sets: no set is loaded (9), each entry only gets the ids of its two fonts. */
void func_02051f54(void) {
    u32 i;

    func_02046398(data_0213d698, 0, 0x88);
    func_02046398(data_0213d8a8, 0, 0x240);
    for (i = 0; i < 9; i++) {
        data_0213d8a8[i].s[0].id = data_0211e2c0[i].id;
        data_0213d8a8[i].s[1].id = data_0211e278[i].id;
    }
    data_0213d698[0].cur = 9;
    data_0213d698[1].cur = 9;
}
