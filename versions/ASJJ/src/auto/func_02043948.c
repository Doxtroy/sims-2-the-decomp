/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

typedef struct {
    u16 a;
    s32 b;
} PR;
M2C_UNK func_02043a58(void *, s32);
M2C_UNK func_02046858();
void *func_02046880(s32);
M2C_UNK func_021073a4();
M2C_UNK func_02107dd0(void *, void *);
extern M2C_UNK data_02131268;
extern M2C_UNK data_02131284;
extern M2C_UNK data_021312a0;

void *func_02043948(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, u16 *arg4) {
    volatile s32 fr[5];
    u8 *z;
    s32 *obj;
    s32 *t;
    s32 cnt;
    u16 *a4;
    u8 *pa;
    u8 *q;

    cnt = arg0[0];
    a4  = arg4;
    if (cnt == -1 && (a4 = arg4, 1)) {
        func_02107dd0(&data_021312a0, &data_02131268);
        func_021073a4();
    }
    z  = (u8 *) fr;
    *z = 0;
    pa = (u8 *) arg0 + 4;
    t  = (s32 *) func_02046880(0x14);
    if (t == NULL) {
        func_02107dd0(&data_021312a0, &data_02131284);
        func_021073a4();
    }
    fr[3] = (s32) t;
    fr[4] = (s32) t;
    fr[1] = (s32) pa;
    fr[2] = (s32) t;
    q     = (u8 *) t + 0xC;
    if (q != NULL) {
        *(u16 *) q       = *a4;
        *(s32 *) (q + 4) = *(s32 *) ((u8 *) a4 + 4);
    }
    obj    = (s32 *) fr[2];
    fr[2]  = 0;
    obj[1] = 0;
    obj[0] = obj[1];
    obj[2] = (s32) ((u32) arg1 | ((u32) obj[2] & 1));
    if (arg2 != 0) {
        *(s32 **) arg1 = obj;
    } else {
        *(s32 **) ((u8 *) arg1 + 4) = obj;
    }
    arg0[0] = arg0[0] + 1;
    func_02043a58(obj, arg0[1]);
    if (arg3 != 0) {
        arg0[2] = (s32) obj;
    }
    t = (s32 *) fr[2];
    if (t != 0) {
        func_02046858(t);
    }
    return obj;
}
