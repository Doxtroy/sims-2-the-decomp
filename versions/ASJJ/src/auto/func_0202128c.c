/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_020117e8(void *, M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK func_02018ac4(M2C_UNK *);
M2C_UNK func_02019674(M2C_UNK *);
M2C_UNK func_0201d10c(M2C_UNK *);
M2C_UNK func_0201d554(M2C_UNK *);
M2C_UNK func_0201d82c(M2C_UNK *);
M2C_UNK func_0201dcd8(M2C_UNK *);
s32 func_0202201c(void *, M2C_UNK);
s32 func_020235e8(void *);
s32 func_02077a1c(void *, M2C_UNK);
M2C_UNK func_0207cb54(void *, M2C_UNK);
M2C_UNK func_0207cce0(void *);
M2C_UNK func_0207d010(void *);
extern u8 data_0213df5c;

void func_0202128c(u8 *arg0) {
    u8 fr[184];
    s32 t;

    func_0201d10c((M2C_UNK *) (fr + 0x00));
    func_0201d554((M2C_UNK *) (fr + 0x3C));
    func_02019674((M2C_UNK *) (fr + 0x60));
    if (func_020235e8(arg0) == 0 || func_020235e8(arg0) == 4) {
        func_0207d010(*(u8 **) &data_0213df5c + 0x21e4);
        func_0207cb54(*(u8 **) &data_0213df5c + 0x21e4, 0x20);
    }
    if (func_020235e8(arg0) == 3) {
        func_0207cce0(*(u8 **) &data_0213df5c + 0x21e4);
        func_0207cb54(*(u8 **) &data_0213df5c + 0x21e4, 0x18);
    }
    if (func_020235e8(arg0) == 2) {
        func_0207cb54(*(u8 **) &data_0213df5c + 0x21e4, 0x1C);
    }
    if (func_020235e8(arg0) == 1 || func_020235e8(arg0) == 5) {
        func_0207cb54(*(u8 **) &data_0213df5c + 0x21e4, 0x24);
    }
    *(u16 *) (*(u8 **) &data_0213df5c + 0x2e08 + 0xE2) = *(u16 *) (*(u8 **) (arg0 + 4) + 0xA);
    func_020117e8(*(u8 **) (arg0 + 4), 0x1E, (M2C_UNK *) (fr + 0x60), 0);
    func_020117e8(*(u8 **) (arg0 + 4), 0x22, (M2C_UNK *) (fr + 0x3C), 0);
    func_0201dcd8((M2C_UNK *) (fr + 0x78));
    *(u8 *) (fr + 0x9B) = 1;
    func_020117e8(*(u8 **) (arg0 + 4), 0x46, (M2C_UNK *) (fr + 0x78), 0);
    t                    = func_0202201c(arg0, 8);
    *(s32 *) (fr + 0x10) = t;
    *(u16 *) (fr + 0x30) = 0x7F;
    func_020117e8(*(u8 **) (arg0 + 4), 3, (M2C_UNK *) (fr + 0x00), 0);
    func_0201d82c((M2C_UNK *) (fr + 0x9C));
    *(u16 *) (fr + 0xAE) = 0x7F;
    func_020117e8(*(u8 **) (arg0 + 4), 0x23, (M2C_UNK *) (fr + 0x9C), 0);
    *(u16 *) (fr + 0x4C) = 0x112;
    *(u16 *) (fr + 0x58) = 0xC8;
    func_020117e8(*(u8 **) (arg0 + 4), 0x22, (M2C_UNK *) (fr + 0x3C), 0);
    if (func_020235e8(arg0) == 0 || func_020235e8(arg0) == 4) {
        *(s32 *) (*(u8 **) &data_0213df5c + 0x7c) = *(s32 *) (*(u8 **) &data_0213df5c + 0x7c) + 1;
    } else {
        *(s32 *) (*(u8 **) &data_0213df5c + 0x80) = *(s32 *) (*(u8 **) &data_0213df5c + 0x80) + 1;
    }
    if (func_020235e8(arg0) == 1) {
        if (*(u8 *) (*(u8 **) &data_0213df5c + 0x2008 + 0xF78) == 3) {
            if (func_02077a1c(*(u8 **) &data_0213df5c + 0x2f80, 0x1E) != 0) {
                *(u8 *) (*(u8 **) &data_0213df5c + 0x2008 + 0xF9B) = *(u8 *) (*(u8 **) &data_0213df5c + 0x2008 + 0xF9B) + 1;
            }
        }
    }
    func_02018ac4((M2C_UNK *) (fr + 0x9C));
    func_02018ac4((M2C_UNK *) (fr + 0x78));
    func_02018ac4((M2C_UNK *) (fr + 0x60));
    func_02018ac4((M2C_UNK *) (fr + 0x3C));
    func_02018ac4((M2C_UNK *) (fr + 0x00));
}
