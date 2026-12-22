/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c, wd;
} Dt;
typedef struct {
    s32 t;
    Dt d;
    u32 hr;
    s32 pad[3];
} Fr;

extern void *data_0213df5c;
extern s32 func_020646f8(void *, s32);
extern void func_02075770(void *);
extern s32 func_020759c0(void *);
extern void func_020d9354(u32 *, s32 *);
extern void func_020d940c(Dt *, s32 *);
extern s32 func_020f57ac(s32, s32);

void func_02075b28(s32 *arg0) {
    Fr f;
    s32 wd;
    s32 lim;
    s32 *p;
    u16 *ph;
    s32 *pc;
    s32 big;
    s32 now;
    if (func_020646f8(data_0213df5c, 0x13) == 0) {
        return;
    }
    if (arg0[3] == -1) {
        arg0[0] = *(s32 *) ((u8 *) data_0213df5c + 0x4814);
        arg0[3] = 0;
    }
    f.t = *(s32 *) ((u8 *) data_0213df5c + 0x4814);
    func_020d940c(&f.d, &f.t);
    wd = f.d.wd;
    if (wd == 6) {
        func_020d9354(&f.hr, &f.t);
        if (f.hr < 11) {
            f.t -= 0x93a80;
        }
    }
    while (wd != 6) {
        f.t -= 0x15180;
        wd -= 1;
        if (wd < 0) {
            wd = 6;
        }
    }
    if (f.t < 0) {
        f.t -= func_020f57ac(f.t + 0x80000000, 0x15180);
    } else {
        f.t -= func_020f57ac(f.t, 0x15180);
    }
    f.t += 0x9ab0;
    while (f.t > arg0[0] && arg0[3] < 2) {
        *(u16 *) (arg0 + 2) += func_020759c0(arg0);
        arg0[0] += 0x93a80;
        arg0[3]++;
    }
    if (f.t <= arg0[0]) {
        return;
    }
    if (arg0[1] + 0x93a80 > *(s32 *) ((u8 *) data_0213df5c + 0x4814)) {
        return;
    }
    func_02075770(arg0);
}
