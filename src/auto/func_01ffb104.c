/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    u8 *data;
    u8 b4;
    u8 type;
    u8 b6;
    u8 b7;
} Ent;

typedef struct Obj {
    Ent *ents;
    u8 pad[6];
    u8 count;
} Obj;

typedef struct A {
    u8 pad[0x24];
    u8 sub[4];
} A;

void func_0200b8b4(u8 *a, s32 i, u8 b6, s32 b5, u8 *p, s32 x);

void func_01ffb104(Obj *o, A *a, s32 x, s32 k) {
    s32 i;
    for (i = 0; i < o->count; i++) {
        u8 *p;
        s32 b6 = o->ents[i].b6;
        s32 b5 = o->ents[i].type;
        Ent *e = &o->ents[i];
        switch (e->type) {
            case 0:
                p = e->data + k * 0x24;
                break;
            case 4:
                p = e->data + k * 0x30;
                break;
            case 5:
                p = e->data + k * 0x24;
                break;
            case 3:
                p = e->data + k * 0x24;
                break;
            default:
                p = 0;
                break;
        }
        func_0200b8b4(a->sub, i, b6, b5, p, x);
    }
}
