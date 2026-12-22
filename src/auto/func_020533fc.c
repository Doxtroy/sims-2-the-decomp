/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020533fcObj {
    void *unk_00;
    s8 unk_04;
} Func020533fcObj;

typedef struct Func020533fcVtbl {
    u8 unk_00[8];
    void (*unk_08)(void **, void *);
    u8 unk_0C[8];
    void (*unk_14)(void **, void *);
} Func020533fcVtbl;

void *func_020533fc(void *arg0, s8 arg1, s32 arg2) {
    Func020533fcObj *obj = arg0;

    obj->unk_00 = &data_02131a24;
    obj->unk_04 = arg1;
    switch (arg2) {
        case 0:
            ((Func020533fcVtbl *) data_0213e3d4)->unk_08(&data_0213e3d4, arg0);
            break;
        case 1:
            ((Func020533fcVtbl *) data_0213e3d4)->unk_14(&data_0213e3d4, arg0);
            break;
    }
    return arg0;
}
