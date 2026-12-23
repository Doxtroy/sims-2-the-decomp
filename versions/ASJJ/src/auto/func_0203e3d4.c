/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef struct {
    u16 v;
} U16One;
typedef struct {
    u8 b[6];
} B6;

extern u16 data_021392c8;
extern U16One data_02131258;
extern B6 data_0213125c;
extern u32 data_0213f4b4;
extern u32 data_027e0004;
extern volatile u32 data_027e0000; // volatile: asm reloads it before every use (ldr r0,[r4])

void func_020f5f70();
void func_020bc52c();
void func_0203cfe4();
void func_0203d23c();
void func_0203cc3c();
void func_020462e0();
s32 func_02051e5c();
void func_02051dbc();
void func_02051b54();
s32 func_020524a8();
void func_0205161c();

void func_0203e3d4(void) {
    u32 sv;
    u32 junk;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s32 w4;
    s32 w5;
    s32 w6;
    U16One hw;
    B6 pal;
    u32 i;
    s32 res;
    s32 set;
    s32 k;

    data_021392c8                = 1;
    sv                           = *(volatile u16 *) 0x04000208 & 0xff;
    *(volatile u16 *) 0x04000208 = 0;
    func_020f5f70(0x0400006c, 0);
    func_020f5f70(0x0400106c, 0);
    pal           = data_0213125c;
    data_027e0004 = data_027e0004 | 0x200;
    data_027e0000 = 0;
    func_020bc52c(data_0213f4b4, 4, 0);
    w4 = 0x80;
    w5 = 0x46;
    w6 = 0x78;
    w3 = 0;
    w0 = 0;
    w1 = 0;
    w2 = 0;
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        hw            = data_02131258;
        func_0203cfe4(w0);
        *(volatile u32 *) (0x04000000 + (data_027e0000 << 12)) &= ~0x1000;
        func_0203d23c(w1, hw);
        func_0203cc3c(w2, w2);
        *(volatile u32 *) (0x04000010 + (data_027e0000 << 12)) = 0;
        *(volatile u16 *) (0x04000050 + (data_027e0000 << 12)) = 0;
        *(volatile u16 *) (0x05000000 + (data_027e0000 << 10)) = 0;
        *(volatile u16 *) (0x05000002 + (data_027e0000 << 10)) = 0xffff;
        func_020462e0(0x05000000 + (data_027e0000 << 10), &pal, 6);
        set = 3;
        for (k = 0; k < 9; k++) {  // first font set that is loaded
            if (func_02051e5c(k, 1) != 0) {
                set = k;
                break;
            }
        }
        if (func_02051e5c(set, 1) != 0) {
            func_02051dbc(hw);
            func_02051b54(set, w3, -1);
            res = func_020524a8(0xc1e);
            func_0205161c(1, w4, w5, w6, res, 1);
        }
    }
    junk                         = *(volatile u16 *) 0x04000208; // volatile: hardware IME register, asm has a dead read
    *(volatile u16 *) 0x04000208 = sv;
}
