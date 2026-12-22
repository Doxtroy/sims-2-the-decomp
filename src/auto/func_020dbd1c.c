/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020dbd1cObj {
    u8 unk_00[0x54];
    u8 unk_54[0x5C];
    // volatile: user file handle, reread on every use here and in func_020dbb68 / func_020dbdb8
    void *volatile unk_B0;
} Func020dbd1cObj;

s32 func_020ff8b4(void *);

void func_020dbd1c(Func020dbd1cObj *s) {
    if (s->unk_B0 != NULL) {
        return;
    }
    func_020ff8b4(s->unk_B0 != NULL ? s->unk_B0 : s->unk_54);
}
