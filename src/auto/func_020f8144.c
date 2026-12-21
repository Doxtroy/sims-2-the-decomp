/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02065200 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
extern void func_020f8144(void);
extern void func_020f7cdc(void *fifo);
void func_020f8144(void) {
    func_020f7cdc((void *) 0x04000400);
    while ((*(volatile u32 *) 0x04000600) & 0x8000000) {
    }
}
