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
extern void *data_02138ee0[];
extern s32 data_02138d60[];
extern u8 data_02138d5c[];
extern List data_02138d74;
extern List data_02138da8;
extern u32 data_02138edc;
void *func_0204655c(u32 size, s32 id, s32 align);
void func_02045618(List *, s8);

void func_0201084c(void) {
    s32 i;
    s32 cur;

    for (i = 0; i < 2; i++) {
        cur                = data_027e0000;
        data_02138ee0[cur] = func_0204655c(0xE0, 3, 4);
        data_02138d60[cur] = 0;
        data_02138d5c[cur] = 0;
        if (cur == 0) {
            data_027e0000 = 1;
        } else {
            data_027e0000 = 0;
        }
    }
    func_02045618(&data_02138d74, 0x1E);
    func_02045618(&data_027e0014, 0x1E);
    func_02045618(&data_02138da8, 0x28);
    func_02045618(&data_027e0048, 0x28);
    data_027e0014.unk_30 = 4;
    data_02138edc        = 0;
}
