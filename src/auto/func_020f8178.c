/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02065194 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
void func_020f7fe8(void);
void func_020f8178(void) {
    while ((*(volatile u32 *) 0x04000600) & 0x8000000) {
    }
    (*(volatile u32 *) 0x04000600) |= 0x8000;
    (*(volatile u16 *) 0x04000060) |= 0x2000;
    (*(volatile u16 *) 0x04000060) |= 0x1000;
    func_020f7fe8();
    (*(volatile u32 *) 0x040004a4) = 0x1f0080;
    (*(volatile u32 *) 0x040004a8) = 0;
    (*(volatile u32 *) 0x040004ac) = 0;
}
