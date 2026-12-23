/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213df5c;
extern s32 data_0213e21c;

void func_02073354(void *);
void func_02064720(u8 *, s32, s32);
void func_02092b08(void *);

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 keys[16];
} Obj;

s32 func_020929e4(Obj *o, s32 i) {
    u8 *base = data_0213df5c;
    u8 c     = o->keys[i];
    s32 *p   = (s32 *) (base + 0x44c8);
    u8 *cnt  = base + 0x24;
    s32 rem  = 6 - *(s32 *) (base + 0x44c8);

    switch (c) {
        case '7':
            (*p)++;
            *cnt -= 1;
            func_02073354(base + 0x4200);
            func_02064720(data_0213df5c, 3, 1);
            break;
        case '8':
            *p = 6;
            *cnt -= rem;
            func_02073354(base + 0x4200);
            func_02064720(data_0213df5c, 3, 1);
            break;
        case '9':
            (*p)--;
            *(s32 *) (base + 0x41e4) = data_0213e21c;
            break;
    }
    o->f8 = 0;
    o->fc = 0;
    func_02092b08(o);
    return 4;
}
