/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *func_020870dc(void *, void *, s32, s32);
extern void func_01ffabc8(u8 *, s32, s32);
extern void func_020276c8(void *);
extern void func_020117e8(void *, s32, void *, void *);
extern void func_0201a49c(void *);
extern void func_02018acc(void *);

typedef struct {
    s32 id;
    s32 a;
    s32 b;
} TblEnt;

typedef struct {
    s32 a, b, c;
} T78;

extern void *data_0213e580;
extern TblEnt data_0211e180[];

void func_02025278(u8 *arg0) {
    u8 F[0x5c];
    u8 *o;
    T78 *p;
    u16 i;
    s32 found;
    s32 w;
    u16 id;

    *(void **) (arg0 + 0x40) = func_020870dc(data_0213e580, *(void **) (arg0 + 4), 0xB, -1);
    o                        = *(u8 **) (arg0 + 0x40);
    if (o == NULL) {
        return;
    }
    if (*(s32 *) (o + 0x134) != 0) {
        return;
    }
    found = 0;
    id    = *(u16 *) (o + 0xA);
    for (i = 0; data_0211e180[i].id != 0x14B; i++) {
        if (id == data_0211e180[i].id) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        return;
    }
    func_01ffabc8(*(u8 **) (arg0 + 4) + 0xE0, 10, 1);
    func_020276c8(F + 0x14);
    *(void **) (F + 0x2C) = *(void **) (arg0 + 0x40);
    *(u16 *) (F + 0x28)   = 0x57;
    *(void **) (F + 0x24) = *(void **) (arg0 + 4);
    func_020117e8(*(void **) (arg0 + 4), 0x21, F + 0x14, arg0);
    func_0201a49c(F + 0x30);
    p                   = (T78 *) (*(u8 **) (arg0 + 0x40) + 0x78);
    w                   = p->a;
    *(s32 *) (F + 0x8)  = w;
    *(s32 *) (F + 0x40) = w;
    w                   = p->b;
    *(s32 *) (F + 0xC)  = w;
    *(s32 *) (F + 0x44) = w;
    w                   = p->c;
    *(s32 *) (F + 0x10) = w;
    *(s32 *) (F + 0x48) = w;
    *(s32 *) (F + 0x0)  = 0xC000;
    *(s32 *) (F + 0x4)  = 0xC000;
    *(s32 *) (F + 0x4C) = 0xC000;
    func_020117e8(*(void **) (arg0 + 4), 6, F + 0x30, arg0);
    func_02018acc(F + 0x30);
    func_02018acc(F + 0x14);
}
