/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 v;
    u8 a;
    u8 b;
    u8 f : 6;
    u8 g : 1;
    u8 h : 1;
} E4;

void func_02082cf0(E4 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4, u8 arg5, u8 arg6) {
    u8 i;
    for (i = 0; i < 0x1E; i++) {
        if (arg1 == arg0[i].f) {
            if (arg2 == 0xD8) {
                arg0[i].f = 0x3F;
                arg0[i].v = 0xD8;
                arg0[i].a = 0x58;
                arg0[i].b = 0;
                arg0[i].g = 0;
                arg0[i].h = 0;
                return;
            }
            arg0[i].f = arg1;
            arg0[i].v = arg2;
            arg0[i].a = arg3;
            arg0[i].b = arg4;
            arg0[i].g = arg5;
            arg0[i].h = arg6;
            return;
        }
    }
    if (arg2 == 0xD8) {
        return;
    }
    for (i = 0; i < 0x1E; i++) {
        if (arg0[i].f == 0x3F) {
            arg0[i].f = arg1;
            arg0[i].v = arg2;
            arg0[i].a = arg3;
            arg0[i].b = arg4;
            arg0[i].g = arg5;
            arg0[i].h = arg6;
            return;
        }
    }
}
