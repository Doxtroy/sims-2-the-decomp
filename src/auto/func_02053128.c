/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 **a;
    u8 *b;
    u8 *base;
    u8 *cur;
    u16 sel;
    u16 n1;
    u16 n2;
} Obj;

void *func_02046880(s32, s32, s32);
void func_02046384(void *, s32, s32);
void *func_02112110(void *, s32, s32, s32, void *, void *);
void func_020528c0(void *, Obj *, u16 *);
void func_020530ec(void);
void func_02052bd0(void);
void func_02052bcc(void);

Obj *func_02053128(Obj *o, u8 *data, u16 sel) {
    u16 *p;
    u32 i;
    s32 k;
    u16 j;

    o->a    = 0;
    o->b    = 0;
    o->sel  = sel;
    o->n1   = 0;
    o->n2   = 0;
    o->n2   = data[0];
    o->n1   = data[1];
    o->cur  = func_02046880(0x800, 3, 4);
    o->base = o->cur;
    func_02046384(o->base, 0, 0x800);
    if (o->n1 != 0) {
        o->a = func_02112110(o->cur, o->n1, 4, 0, func_020530ec, 0);
        o->cur += o->n1 * 4 + 8;
        for (i = 0; i < o->n1; i++) {
            o->a[i] = data + 4 + i * 0x10;
        }
    }
    p = (u16 *) (data + *(u16 *) (data + 2) + 4);
    if (o->n2 != 0) {
        o->b = func_02112110(o->cur, 2, 0x24, 8, func_02052bd0, func_02052bcc);
        o->cur += 0x50;
        k = 0;
        for (j = 0; j < o->n2; j++) {
            if (j == 0 || j == o->sel) {
                func_020528c0(o->b + k++ * 0x24, o, p);
            }
            p = (u16 *) ((u8 *) p + *p);
        }
    }
    return o;
}
