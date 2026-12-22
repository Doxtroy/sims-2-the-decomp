/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *func_020468a0(s32, s32, s32);
extern void *func_02046894(s32, s32, s32);
extern void func_02046398(void *, s32, s32);
extern void func_020b73c4(void);
extern void func_020bb824(s32, s32, void *, s32, s32, s32);

typedef struct {
    u8 a, b, c, d, on;
} E;
typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 f4;
    s8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    u8 be;
    E e[4];
    s32 f24;
    s32 f28;
    s8 b2c;
    u8 b2d;
    u8 pad2e[0x8c - 0x2e];
    s8 b8c;
    u8 pad8d[3];
} G;
extern G *data_0213f49c;
extern void *data_0213f498;
extern u8 data_0212612c;
extern u8 *data_0213df5c;
void func_020b836c(s32 arg0, s8 arg1) {
    u8 i;
    data_0213f49c = func_020468a0(0x90, 3, 4);
    func_02046398(data_0213f49c, 0, 0x90);
    data_0213f498 = func_02046894(0x1000, 3, 4);
    func_02046398(data_0213f498, 0, 0x1000);
    data_0213f49c->b8c = arg1;
    data_0213f49c->f4  = arg0;
    func_020bb824(data_0213f49c->f4 + 0x1A4, 1, &data_0212612c, 8, 0, 0);
    data_0213f49c->f24 = 0;
    data_0213f49c->f28 = *(s32 *) (data_0213df5c + 0x468c);
    data_0213f49c->b0  = 0;
    data_0213f49c->b9  = 0;
    data_0213f49c->ba  = 0;
    data_0213f49c->bb  = 0x10;
    data_0213f49c->bc  = 0x10;
    data_0213f49c->bd  = 1;
    data_0213f49c->be  = 0;
    data_0213f49c->b2c = 10;
    data_0213f49c->b8  = 0;
    data_0213f49c->b2d = 0;
    for (i = 0; i < 4; i++) {
        data_0213f49c->e[i].on = 0;
    }
    func_020b73c4();
}
