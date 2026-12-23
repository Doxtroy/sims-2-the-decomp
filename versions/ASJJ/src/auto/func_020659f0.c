/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK data_0213df5c;
extern M2C_UNK data_0213e0a8;
void func_02074c80(u8 *);
void func_020730cc(u8 *);
void func_02075b28(u8 *);
void func_0200e9d0(void *, u16, s32);
void func_020d54a8(s32);
void func_020884f0(void *, void *, s32, s32, s32);

void func_020659f0(u8 *arg0) {
    void *p;
    s32 d;

    func_02074c80(arg0 + 0x216c);
    *(u8 *) (arg0 + 0x21e1) = 0;
    func_020730cc(arg0 + 0x4200);
    func_02075b28(arg0 + 0x41ec);
    if (*(u16 *) (arg0 + 0x47c8) != 0xFFFF) {
        d = (s32) ((s64) * (s32 *) (arg0 + 0x4814) - *(s32 *) (arg0 + 0x47cc));
        if (d >= 0xE10) {
            p = *(void **) (*(u8 **) &data_0213e0a8 + 0xF8);
            func_0200e9d0(p, *(u16 *) (arg0 + 0x47c6), 1);
            *(u16 *) (arg0 + 0x47c8) = 0xFFFF;
        }
    }
    if (*(u8 *) (*(u8 **) &data_0213df5c + 0x2008 + 0xF6C) == 0) {
        return;
    }
    func_020d54a8(0x172);
    p = *(void **) (*(u8 **) &data_0213e0a8 + 0xF8);
    func_020884f0((u8 *) p + 0x214, p, 3, 2, 0x24);
    *(u8 *) (*(u8 **) &data_0213df5c + 0x2008 + 0xF6C) = 0;
}
