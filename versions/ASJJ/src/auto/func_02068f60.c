/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u16 func_020187e4(void *);
void func_020d54a8(s32);
void func_0205e260(void *);
void func_0204811c(s32, s32, s32, s32, s32, s32);

extern void *data_0213df5c;
extern void *data_0213e0a8;
extern s32 data_02139a84;

void func_02068f60(u8 *arg0) {
    s32 temp_r0;
    void *base;

    if (*(s32 *) data_0213df5c & 0x80) {
        return;
    }
    if ((*(s32 *) (arg0 + 4) & 1) != 1) {
        return;
    }
    if (*(s32 *) (*(u8 **) (arg0 + 0x90) + 0x6C) != 0) {
        return;
    }
    temp_r0 = *(s32 *) ((u8 *) data_0213e0a8 + 0xF8);
    if (temp_r0 == 0) {
        return;
    }
    if (func_020187e4((u8 *) temp_r0 + 0xE0) != 7) {
        return;
    }
    if (*((u8 *) data_0213df5c + 0x303d) == 0) {
        return;
    }
    func_020d54a8(0x16A);
    base = data_0213df5c;
    if (*((u8 *) base + 0x31c6) != 0) {
        func_0205e260((u8 *) base + 0x3038);
        return;
    }
    func_0204811c(data_02139a84, 8, 1, 0, 0, 0);
}
