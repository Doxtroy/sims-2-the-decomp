/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct List {
    u8 pad_00[0x30];
    u16 unk_30;
    s8 unk_32;
    u8 pad_33;
} List;

extern s32 data_027e0000;
extern List data_027e0014;
extern List data_027e0048;
extern void *data_021392c0[];
extern s32 data_02139140[];
extern u8 data_0213913c[];
extern List data_02139154;
extern List data_02139188;
extern u32 data_021392bc;
void *func_020464d0(u32 size, s32 id, s32 align);
void func_0204558c(List *, s8);

void func_0201084c(void) {
    s32 i;
    s32 cur;

    for (i = 0; i < 2; i++) {
        cur                = data_027e0000;
        data_021392c0[cur] = func_020464d0(0xE0, 3, 4);
        data_02139140[cur] = 0;
        data_0213913c[cur] = 0;
        if (cur == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
    }
    func_0204558c(&data_02139154, 0x1E);
    func_0204558c(&data_027e0014, 0x1E);
    func_0204558c(&data_02139188, 0x28);
    func_0204558c(&data_027e0048, 0x28);
    data_027e0014.unk_30 = 4;
    data_021392bc        = 0;
}
