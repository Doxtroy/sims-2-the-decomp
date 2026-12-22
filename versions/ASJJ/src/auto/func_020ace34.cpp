/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x19];
    u8 f19;
} A;
typedef struct {
    u8 pad[0x8c];
    u8 f8c;
} B;
typedef struct {
    u8 pad[0x10c];
    B **list;
    u32 *arr;
    s32 f104;
} O;

extern "C" {
extern s32 data_027e0000;
extern u32 data_027e0004;
extern A *data_02139a84;
extern u8 data_021255a4[];

void func_0204811c(A *, s32, s32, s32, s32, s32);
void func_020d54a8(s32);
void func_020acbc8(O *, s32);
s32 func_020893e8(void *);
void func_02016700(u32, void *);
void func_02049b14(u32, s32);

void func_020ace34(O *arg0) {
    s32 k;
    s32 r;
    if (data_027e0004 & (0x20 << data_027e0000)) {
        return;
    }
    k                  = 0;
    r                  = data_02139a84->f19;
    data_02139a84->f19 = k;
    if (r != 0) {
        func_0204811c(data_02139a84, 0x12, 1, 2, arg0->f104, k);
        return;
    }
    r                  = arg0->list[0]->f8c;
    arg0->list[0]->f8c = k;
    if (r != 0) {
        func_020d54a8(0x159);
        func_020acbc8(arg0, 0);
        return;
    }
    r                  = arg0->list[1]->f8c;
    arg0->list[1]->f8c = k;
    if (r != 0) {
        func_020d54a8(0x159);
        func_020acbc8(arg0, 1);
        return;
    }
    r                  = arg0->list[2]->f8c;
    arg0->list[2]->f8c = k;
    if (r != 0) {
        func_020d54a8(0x159);
        func_020acbc8(arg0, 2);
        return;
    }
    r                  = arg0->list[3]->f8c;
    arg0->list[3]->f8c = k;
    if (r != 0) {
        func_020d54a8(0x160);
        func_0204811c(data_02139a84, 0x12, 1, 2, arg0->f104, 0);
        return;
    }
    s32 ret = func_020893e8((u8 *) arg0 + 0x2c);
    switch (ret) {
        case 0xc37:
        case 0xc38:
        case 0xc39: {
            s32 i = 0;
            u8 *p = data_021255a4;
            do {
                if (i == ret + (s32) 0xfffff3c9) {
                    func_02016700(arg0->arr[i], p + 8);
                    func_02049b14(arg0->arr[i], 2);
                } else {
                    func_02016700(arg0->arr[i], p);
                    func_02049b14(arg0->arr[i], 1);
                }
                i++;
                p += 0x10;
            } while (i < 3);
            break;
        }
        case 0xc3a:
        case 0xc3b:
        default:
            break;
    }
}
}
