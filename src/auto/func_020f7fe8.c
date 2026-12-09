/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 func_020f7dc4(s32 *);
s32 func_020f7d98(s32 *);

/* geometry engine matrix registers at 0x04000440 */
typedef struct Func020f7fe8MtxRegs {
    s32 mode;     /* 0x00 */
    s32 push;     /* 0x04 */
    s32 pop;      /* 0x08 */
    s32 store;    /* 0x0C */
    s32 restore;  /* 0x10 */
    s32 identity; /* 0x14 */
} Func020f7fe8MtxRegs;

void func_020f7fe8(void) {
    s32 pvLevel;
    s32 pjLevel;

    *(volatile s32 *) 0x04000600 |= 0x8000;
    do {

    } while (func_020f7dc4(&pvLevel) != 0);
    do {

    } while (func_020f7d98(&pjLevel) != 0);
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->mode     = 3;
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->identity = 0;
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->mode     = 0;
    if (pjLevel != 0) {
        ((volatile Func020f7fe8MtxRegs *) 0x04000440)->pop = pjLevel;
    }
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->mode     = 2;
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->pop      = pvLevel;
    ((volatile Func020f7fe8MtxRegs *) 0x04000440)->identity = 0;
}
