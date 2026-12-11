/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_0201d124(void *);                         /* extern */
void func_02026be8(void *);                         /* extern */
void func_020276c8(void *);                         /* extern */
void func_020269b4(void *);                         /* extern */
void func_02019cdc(void *);                         /* extern */
void func_0201ca08(void *);                         /* extern */
void func_02018888(s32, s32, void *, void *);       /* extern */
void func_020117e8(s32, s32, void *, void *);       /* extern */
void *func_02014eac(void *, s32);                   /* extern */
void func_02018acc(void *);                         /* extern */

s32 func_020338a0(void *arg0, void *arg1) {
    u8 fr[0x144];
    void *r;
    s32 t;
    u8 *q;

    func_0201d124(fr + 0x20);
    func_02026be8(fr + 0x5C);
    func_020276c8(fr + 0x78);
    func_020269b4(fr + 0xF8);
    func_02019cdc(fr + 0x94);
    func_0201ca08(fr + 0xC4);
    *(u16 *) (fr + 0x128) = 0x2C;
    *(s32 *) (fr + 0x124) = 0;
    *(u16 *) (fr + 0x114) = 0;
    func_02018888(*(s32 *) ((u8 *) arg0 + 4) + 0xE0, 8, fr + 0xF8, 0);
    *(void **) (fr + 0x3C) = arg1;
    *(u16 *) (fr + 0x50)   = 0x2C;
    func_02018888(*(s32 *) ((u8 *) arg0 + 4) + 0xE0, 3, fr + 0x20, 0);
    *(void **) (fr + 0x3C) = arg1;
    *(u16 *) (fr + 0x50)   = 0x2B;
    func_02018888(*(s32 *) ((u8 *) arg0 + 4) + 0xE0, 3, fr + 0x20, 0);
    *(void **) (fr + 0x88) = arg1;
    *(u16 *) (fr + 0x8C)   = 0x2F;
    func_02018888(*(s32 *) ((u8 *) arg0 + 4) + 0xE0, 0x21, fr + 0x78, 0);
    *(void **) (fr + 0x3C) = arg1;
    *(u16 *) (fr + 0x50)   = 0x52;
    func_02018888(*(s32 *) ((u8 *) arg0 + 4) + 0xE0, 3, fr + 0x20, 0);
    q                    = (u8 *) arg1 + 0x78;
    t                    = *(s32 *) q;
    *(s32 *) (fr + 0x8)  = t;
    *(s32 *) (fr + 0xA4) = t;
    t                    = *(s32 *) (q + 4);
    *(s32 *) (fr + 0xC)  = t;
    *(s32 *) (fr + 0xA8) = t;
    t                    = *(s32 *) (q + 8);
    *(s32 *) (fr + 0x10) = t;
    *(s32 *) (fr + 0xAC) = t;
    func_020117e8(*(s32 *) ((u8 *) arg0 + 4), 0x10, fr + 0x94, 0);
    r                    = func_02014eac(arg1, *(s32 *) ((u8 *) arg0 + 4) + 0x78);
    t                    = *(s32 *) ((u8 *) r + 4);
    *(s32 *) (fr + 0x14) = t;
    *(s32 *) (fr + 0xD4) = t;
    t                    = *(s32 *) ((u8 *) r + 8);
    *(s32 *) (fr + 0x18) = t;
    *(s32 *) (fr + 0xD8) = t;
    t                    = *(s32 *) ((u8 *) r + 0xC);
    *(s32 *) (fr + 0x1C) = t;
    *(s32 *) (fr + 0xDC) = t;
    *(s32 *) (fr + 0x0)  = 0x1000;
    *(s32 *) (fr + 0x4)  = 0x1000;
    *(s32 *) (fr + 0xE8) = 0x1000;
    fr[0xF2]             = 1;
    func_020117e8(*(s32 *) ((u8 *) arg0 + 4), 0x1B, fr + 0xC4, 0);
    func_02018acc(fr + 0xC4);
    func_02018acc(fr + 0x94);
    func_02018acc(fr + 0xF8);
    func_02018acc(fr + 0x78);
    func_02018acc(fr + 0x5C);
    func_02018acc(fr + 0x20);
    return 2;
}
