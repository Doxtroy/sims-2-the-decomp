/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func0204460cFile {
    u8 unk_00[0x44];
    s8 unk_44;
    s8 unk_45;
    u8 unk_46[0x2];
} Func0204460cFile;

s32 func_020ff8fc(M2C_UNK *, M2C_UNK *);            /* extern */
M2C_UNK func_020ffc4c(void *);                      /* extern */
M2C_UNK func_020ffc74(M2C_UNK);                     /* extern */
s32 func_020ffd24(M2C_UNK *, s32);                  /* extern */

void func_0204460c(void) {
    func_020ffc74(3);
    func_020ffd24(&data_02139cb4, func_020ffd24(NULL, 0));
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 0;
    ((Func0204460cFile *) &data_027e007c)->unk_44 = 0;
    func_020ffc4c(&data_027e007c);
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 1;
    if (func_020ff8fc(&data_027e007c, &data_021317ac) != 0) {
        ((Func0204460cFile *) &data_027e007c)->unk_44 = 1;
    }
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 0;
}
