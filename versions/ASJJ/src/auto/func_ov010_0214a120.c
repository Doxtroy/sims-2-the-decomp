/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

void func_02051dbc(H16);
void func_02051b54(s32, s32, s32);
void func_02051b30(s32);
void *func_020524a8(s32);
void func_02083ea4(u8 *, u8 *, s32 *, void *, s32, s32);
void func_02083e80(u8 *, u8 *, s32, s32);
void func_02083fb4(s32, s32, s32, s32);
s32 func_02051578(s32, s32, u8 *, s32, void *, s32);
void func_0203c878(s32, s32, s32, s32, s32);
void func_0205134c(s32, s32, s32, void *, s32);
extern s32 data_0213df5c;
extern u16 data_ov010_02152634;
extern u8 data_ov010_02152a00;

void func_ov010_0214a120(u8 *arg0) {
    H16 h;
    s32 spC;
    u8 r6;
    s32 r5;
    u8 *r4;
    void *var3;
    s32 r4s;

    r6  = arg0[0x1e6];
    spC = 0;
    h.v = data_ov010_02152634;
    func_02051dbc(*(H16 *) &data_ov010_02152634);
    func_02051b54(3, 0, -1);
    func_02051b30(0xc);
    *(s32 *) (arg0 + 0x1d0) = 0;
    r5                      = r6 * 0x28;
    r4                      = arg0 + 0x15b + r5;
    *(s32 *) (arg0 + 0x1d4) = 0;
    if (!(r4[0] & 1)) {
        if (arg0[0x1ea] & 1) {
            var3 = func_020524a8(*(s32 *) (arg0 + r5 + 0x150));
        } else if (data_ov010_02152a00 != 0) {
            var3 = arg0 + 0x1f7 + r6 * 0x10;
        } else {
            var3 = (void *) (data_0213df5c + 0x53);
        }
    } else {
        var3 = func_020524a8(*(s32 *) (arg0 + r5 + 0x150));
    }
    func_02083ea4(arg0 + 0x1d0, arg0 + 0x1d4, &spC, var3, 0, 0);
    func_02083e80(arg0 + 0x1c8, arg0 + 0x1cc, *(s32 *) (arg0 + 0x1d0), *(s32 *) (arg0 + 0x1d4));
    *(s32 *) (arg0 + 0x1d8) = *(s32 *) (arg0 + 0x1c8) * 8 + ((*(s32 *) (arg0 + 0x1d0) * 8) / 2);
    *(s32 *) (arg0 + 0x1dc) = (*(s32 *) (arg0 + 0x1d0) - 2) * 8;
    *(s32 *) (arg0 + 0x1e0) = (*(s32 *) (arg0 + 0x1cc) + 1) * 8 + 3;
    spC += 1;
    func_02083ea4(arg0 + 0x1d0, arg0 + 0x1d4, &spC, func_020524a8(0x6b4), 0, 0);
    func_02083e80(arg0 + 0x1c8, arg0 + 0x1cc, *(s32 *) (arg0 + 0x1d0), *(s32 *) (arg0 + 0x1d4));
    *(s32 *) (arg0 + 0x1d8) = *(s32 *) (arg0 + 0x1c8) * 8 + ((*(s32 *) (arg0 + 0x1d0) * 8) / 2);
    *(s32 *) (arg0 + 0x1dc) = (*(s32 *) (arg0 + 0x1d0) - 2) * 8;
    *(s32 *) (arg0 + 0x1e0) = (*(s32 *) (arg0 + 0x1cc) + 1) * 8 + 3;
    func_02083fb4(*(s32 *) (arg0 + 0x1c8), *(s32 *) (arg0 + 0x1cc), *(s32 *) (arg0 + 0x1d0), *(s32 *) (arg0 + 0x1d4));
    if (!(r4[0] & 1)) {
        if (arg0[0x1ea] & 1) {
            var3 = func_020524a8(*(s32 *) (arg0 + r5 + 0x150));
        } else if (data_ov010_02152a00 != 0) {
            var3 = arg0 + 0x1f7 + r6 * 0x10;
        } else {
            var3 = (void *) (data_0213df5c + 0x53);
        }
    } else {
        var3 = func_020524a8(*(s32 *) (arg0 + r5 + 0x150));
    }
    r4s = func_02051578(0x3e, *(s32 *) (arg0 + 0x1d8), arg0 + 0x1e0, *(s32 *) (arg0 + 0x1dc), var3, 1);
    *(s32 *) (arg0 + 0x1e0) += 0xc;
    func_02051578(r4s, *(s32 *) (arg0 + 0x1d8), arg0 + 0x1e0, *(s32 *) (arg0 + 0x1dc), func_020524a8(0x6b4), 1);
    func_02051dbc(h);
    func_02051b54(3, 0, -1);
    func_02051b30(0xc);
    func_0203c878(0, 0, 0, 0x20, 2);
    func_0205134c(0xa, 0x80, 2, func_020524a8(0x6cf), 1);
}
