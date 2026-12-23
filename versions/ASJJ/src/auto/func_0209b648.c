/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_02010c28(void *);
s32 func_02064254(void *);
void func_02026c30(u8 *);
void func_020117e8(u8 *, s32, u8 *, s32);
void func_020481a0(void *, s32, s32, s32, s32);
void func_0204813c(void *, s32, s32, s32, s32);
void func_02018ac4(u8 *);
u8 func_02084634(s32, s32);

typedef struct {
    u8 pad0[0x4420];
    volatile s32 t[0x29];
    u8 pad4bc[2];
    u8 a;
    u8 b;
    u8 pad4c0[0x480c - 0x44c0];
    s32 cur;
} G;

extern G *data_0213df5c;
extern u8 *data_0213e0a8;
extern u8 *data_02139a84;

void func_0209b648(u8 *arg0) {
    u8 buf[0x1c];
    u8 a;
    u8 b;
    s32 st;
    s32 cur;
    volatile s32 *t;
    u8 *p;
    s32 v;

    a  = arg0[0x19];
    st = *(s32 *) (data_0213e0a8 + 0xf4);
    b  = arg0[0x1a];
    if ((u32) (st - 0x16) <= 1) {
        a = data_0213df5c->a;
        b = data_0213df5c->b;
    } else {
        t   = data_0213df5c->t;
        cur = data_0213df5c->cur;
        if (cur < t[a]) {
            if (t[a] - cur < 0x3840) {
                a = 0x17;
            } else {
                a = 0x16;
            }
            data_0213df5c->a = st;
            b                = 0;
            data_0213df5c->b = func_02084634(*(s32 *) (data_0213e0a8 + 0xfc), *(s32 *) (data_0213e0a8 + 0xf8) + 0x78);
        }
    }
    if (*(void **) (arg0 + 0x1c) != 0) {
        func_02010c28(*(void **) (arg0 + 0x1c));
        return;
    }
    if (func_02064254(data_0213df5c) == 0) {
        return;
    }
    p = *(u8 **) (data_02139a84 + 0xdac);
    if (p != NULL) {
        v = *(s32 *) (p + 4);
    } else {
        v = 0x32;
    }
    if (v == 0xc) {
        *(s32 *) (p + 0x6c) = 2;
    }
    func_02026c30(buf);
    *(s32 *) (buf + 0x10) = 2;
    func_020117e8(*(u8 **) (data_0213e0a8 + 0xf8), 0x26, buf, 0);
    func_020481a0(data_02139a84, 2, 0, a, b);
    func_0204813c(data_02139a84, 0xc, 4, 0, 0);
    func_02018ac4(buf);
}
