/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

extern void func_0203c7cc(s32, s32, s32, s32, s32);
extern void func_020512c0(s32, s32, s32, u8 *, s32);
extern void func_020519b4(s32);
extern void func_020519d8(s32, s32, s32);
extern void func_02051b08(S16);
extern u8 *func_020521e0(s32);
extern s32 func_020c481c(void);
extern void func_020d5880(s32);
extern void func_ov010_0214afc8(u8 *, s32);
extern void func_ov010_0214b264(u8 *, u8 *, s32);
extern void func_ov010_0214c110(u8 *, s32, s32);
extern void func_ov010_0214c21c(u8 *, u8 *, s32);
extern s32 func_0201661c(u8 *, void *, u16, s32);
extern S16 data_ov010_021529d4;
extern u8 data_ov010_02152da0;
extern u8 data_ov010_02152da4;
extern u8 data_ov010_02152b00[];
extern u8 data_ov010_02152a2c[];
extern u16 data_ov010_02152af4[];
extern u8 data_ov010_02152a5c[];
extern u16 data_ov010_02152a28;
extern u8 data_ov010_02152abc[];
extern u16 data_ov010_02152a1c;
extern u8 data_ov010_02152ac4[];

static inline void Fade(s32 id) {
    func_02051b08(data_ov010_021529d4);
    func_020519d8(3, 0, -1);
    func_020519b4(0xc);
    func_0203c7cc(0, 0, 0, 0x20, 2);
    func_020512c0(0xa, 0x80, 2, func_020521e0(id), 1);
}

static inline void SetAnim(u8 *s, s32 a) {
    if (s[0x80] != a) {
        s[0x80] = a;
        s[0x82] = s[0x82] | 1;
        s[0x81] = 0;
    }
}

static inline s32 Done(u8 *s) {
    return (*(u32 *) (s + 4) & 0x400000) ? 1 : 0;
}

void func_ov010_0214c364(u8 *s) {
    volatile s32 tmp[29];
    u8 *o;
    u8 st;
    s32 a0;
    u8 a1;
    u8 cur;
    s32 m;
    s32 n;
    u8 *q;
    u8 *e;
    u8 *spr;
    s32 v;
    s32 x;
    s32 y;
    u8 *pb;
    u8 *r;
    u8 *p;
    s32 j;
    u32 b;
    u8 f;

    o   = *(u8 **) (s + 0x90);
    st  = s[0x80];
    a0  = s[0xa0];
    a1  = s[0xa1];
    cur = o[0x1e6];
    switch (st) {
        case 1:
            if (Done(s) == 0) {
                return;
            }
            if (a0 >= 0x30 && a0 <= 0x33) {
                *(s32 *) (o + 0xc) = 5;
                SetAnim(s, 0);
                Fade(0x6d4);
                return;
            }
            m = cur * 0x28;
            n = ((u32) ((o + m)[0x159] << 24)) >> 28;
            SetAnim(s, 2);
            if (a0 < 0x34) {
                func_0201661c(s, data_ov010_02152a5c, data_ov010_02152af4[2], 0);
            } else {
                func_0201661c(s, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            }
            q                = *(u8 **) (*(u8 **) (s + 0x90) + m + n * 4 + 0x13c);
            *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            q                = *(u8 **) (*(u8 **) (*(u8 **) (s + 0x90) + m + n * 4 + 0x13c) + 0x74);
            *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
            return;
        case 2:
            if (Done(s) == 0) {
                return;
            }
            func_ov010_0214afc8(o, a0);
            return;
        case 3:
            v      = *(s32 *) (s + 0x88);
            tmp[1] = v;
            if (*(s32 *) (s + 0x50) == v) {
                SetAnim(s, 0);
                *(s32 *) (*(u8 **) (s + 0x90) + 0xc) = s[0x86];
                return;
            }
            func_ov010_0214c21c(o, s, s[0xa3]);
            return;
        case 4:
            if (Done(s) == 0) {
                return;
            }
            SetAnim(s, 5);
            x                   = (data_ov010_02152b00[a1] + 8) << 12;
            tmp[0]              = x;
            tmp[2]              = x;
            *(s32 *) (s + 0x88) = x;
            o                   = *(u8 **) (s + 0x90);
            func_ov010_0214c110(o, cur, ((u32) ((o + cur * 0x28)[0x159] << 24)) >> 28);
            return;
        case 5:
            v      = *(s32 *) (s + 0x88);
            tmp[3] = v;
            if (*(s32 *) (s + 0x50) == v) {
                if (a0 < 0x30) {
                    SetAnim(s, 0xb);
                    *(s32 *) (*(u8 **) (s + 0x90) + 0xc) = 7;
                    o                                    = *(u8 **) (s + 0x90);
                    if (!(o[0x1ea] & 0x40) && data_ov010_02152da4 == 0 && o[0x1e7] == 0 && cur == 0 &&
                        data_ov010_02152da0 == 0) {
                        *(s32 *) (o + 0x1c)                = 2;
                        *(s32 *) (*(u8 **) (s + 0x90) + 8) = 0xd;
                        (*(u8 **) (s + 0x90))[0x1e8]       = 3;
                        (*(u8 **) (s + 0x90))[0x1ea]       = (*(u8 **) (s + 0x90))[0x1ea] | 0x40;
                    }
                    func_ov010_0214b264(*(u8 **) (s + 0x90), *(u8 **) (s + 0x74), a0);
                    func_0201661c(s, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
                    e                                       = *(u8 **) (s + 0x90) + cur * 0x28;
                    n                                       = ((u32) (e[0x159] << 24)) >> 28;
                    spr                                     = *(u8 **) (e + n * 4 + 0x13c);
                    x                                       = 0x89000;
                    tmp[4]                                  = x;
                    tmp[16]                                 = x;
                    *(s32 *) (spr + 0x54)                   = x;
                    tmp[5]                                  = x;
                    tmp[17]                                 = x;
                    *(s32 *) (*(u8 **) (spr + 0x74) + 0x54) = x;
                    y                                       = (data_ov010_02152a2c[n] + 8) << 12;
                    tmp[6]                                  = y;
                    tmp[18]                                 = y;
                    *(s32 *) (spr + 0x50)                   = y;
                    tmp[7]                                  = y;
                    tmp[19]                                 = y;
                    *(s32 *) (*(u8 **) (spr + 0x74) + 0x50) = y;
                    *(s32 *) (spr + 0x14)                   = (*(s32 *) (spr + 0x14) & ~0xc00) | 0xc00;
                    q                                       = *(u8 **) (spr + 0x74);
                    *(s32 *) (q + 0x14)                     = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
                    *(u32 *) (spr + 4)                      = *(u32 *) (spr + 4) & ~1;
                    q                                       = *(u8 **) (spr + 0x74);
                    *(u32 *) (q + 4)                        = *(u32 *) (q + 4) & ~1;
                    *(u8 **) (s + 0x74)                     = 0;
                    return;
                } else if (a0 < 0x32) {
                    SetAnim(s, 6);
                    return;
                } else {
                    SetAnim(s, 8);
                    return;
                }
            }
            func_ov010_0214c21c(o, s, 1);
            return;
        case 6:
            SetAnim(s, 7);
            func_ov010_0214b264(*(u8 **) (s + 0x90), *(u8 **) (s + 0x74), a0);
            func_0201661c(*(u8 **) (s + 0x74), data_ov010_02152abc, data_ov010_02152a28, 0);
            q                                       = *(u8 **) (s + 0x74);
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) | 0x10;
            e                                       = *(u8 **) (s + 0x90) + cur * 0x28;
            n                                       = ((u32) (e[0x159] << 24)) >> 28;
            spr                                     = *(u8 **) (e + n * 4 + 0x13c);
            x                                       = 0x89000;
            tmp[8]                                  = x;
            tmp[20]                                 = x;
            *(s32 *) (spr + 0x54)                   = x;
            tmp[9]                                  = x;
            tmp[21]                                 = x;
            *(s32 *) (*(u8 **) (spr + 0x74) + 0x54) = x;
            y                                       = (data_ov010_02152a2c[n] + 8) << 12;
            tmp[10]                                 = y;
            tmp[22]                                 = y;
            *(s32 *) (spr + 0x50)                   = y;
            tmp[11]                                 = y;
            tmp[23]                                 = y;
            *(s32 *) (*(u8 **) (spr + 0x74) + 0x50) = y;
            *(s32 *) (spr + 0x14)                   = (*(s32 *) (spr + 0x14) & ~0xc00) | 0xc00;
            q                                       = *(u8 **) (spr + 0x74);
            *(s32 *) (q + 0x14)                     = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
            *(u32 *) (spr + 4)                      = *(u32 *) (spr + 4) & ~1;
            q                                       = *(u8 **) (spr + 0x74);
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) & ~1;
            func_020d5880(0x25c);
            return;
        case 7:
            if (Done(*(u8 **) (s + 0x74)) == 0) {
                return;
            }
            *(u8 **) (s + 0x74) = 0;
            SetAnim(s, 0xb);
            func_0201661c(s, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            *(s32 *) (*(u8 **) (s + 0x90) + 0xc) = 7;
            return;
        case 8:
            SetAnim(s, 9);
            func_ov010_0214b264(*(u8 **) (s + 0x90), *(u8 **) (s + 0x74), a0);
            func_0201661c(*(u8 **) (s + 0x74), data_ov010_02152ac4, data_ov010_02152a1c, 0);
            q                                       = *(u8 **) (s + 0x74);
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) | 0x10;
            e                                       = *(u8 **) (s + 0x90) + cur * 0x28;
            n                                       = ((u32) (e[0x159] << 24)) >> 28;
            spr                                     = *(u8 **) (e + n * 4 + 0x13c);
            x                                       = 0x89000;
            tmp[12]                                 = x;
            tmp[24]                                 = x;
            *(s32 *) (spr + 0x54)                   = x;
            tmp[13]                                 = x;
            tmp[25]                                 = x;
            *(s32 *) (*(u8 **) (spr + 0x74) + 0x54) = x;
            y                                       = (data_ov010_02152a2c[n] + 8) << 12;
            tmp[14]                                 = y;
            tmp[26]                                 = y;
            *(s32 *) (spr + 0x50)                   = y;
            tmp[15]                                 = y;
            tmp[27]                                 = y;
            *(s32 *) (*(u8 **) (spr + 0x74) + 0x50) = y;
            *(s32 *) (spr + 0x14)                   = (*(s32 *) (spr + 0x14) & ~0xc00) | 0xc00;
            q                                       = *(u8 **) (spr + 0x74);
            *(s32 *) (q + 0x14)                     = (*(s32 *) (q + 0x14) & ~0xc00) | 0x800;
            *(u32 *) (spr + 4)                      = *(u32 *) (spr + 4) & ~1;
            q                                       = *(u8 **) (spr + 0x74);
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) & ~1;
            func_020d5880(0x25f);
            return;
        case 9: {
            u8 *o9;
            s32 n9;
            s32 m9;
            u8 *r9;
            u8 *o2;
            s32 j9;
            u8 *p9;

            if (Done(*(u8 **) (s + 0x74)) == 0) {
                return;
            }
            SetAnim(s, 0);
            (*(u8 **) (s + 0x90) + a1 * 0x2c)[0x56] = 0;
            q                                       = *(u8 **) (s + 0x74);
            m9                                      = cur * 0x28;
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) & ~1;
            q                                       = *(u8 **) (*(u8 **) (s + 0x74) + 0x74);
            *(u32 *) (q + 4)                        = *(u32 *) (q + 4) & ~1;
            *(u8 **) (s + 0x74)                     = 0;
            o9                                      = *(u8 **) (s + 0x90);
            e                                       = o9 + m9;
            if (e[0x15b] & 1) {
                n9 = ((u32) (e[0x159] << 24)) >> 28;
                b  = o9[0x1e4];
                if (b < o9[0x1e5]) {
                    q         = o9 + 0x154 + m9;
                    pb        = q + n9;
                    q[n9]     = (*(u8 **) (o9 + 0x1c4))[b];
                    o9[0x1e4] = o9[0x1e4] + 1;
                } else {
                    q     = o9 + 0x154 + m9;
                    q[n9] = 0xff;
                    pb    = q + n9;
                }
                r9 = o9 + 0x13c + m9;
                func_ov010_0214b264(o9, ((u8 **) r9)[n9], *pb);
                if ((data_ov010_02152da0 != 0 && cur != func_020c481c()) || ((o9 + m9)[0x15b] & 1)) {
                    q                = ((u8 **) r9)[n9];
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                    q                = *(u8 **) (((u8 **) r9)[n9] + 0x74);
                    *(u32 *) (q + 4) = *(u32 *) (q + 4) & ~1;
                }
                o2 = *(u8 **) (s + 0x90);
                p9 = o2 + m9;
                j9 = 0;
                do {
                    if (p9[0x154] != 0xff) {
                        break;
                    }
                    j9 = j9 + 1;
                    p9 = p9 + 1;
                } while (j9 < 5);
                if (j9 >= 5) {
                    q     = o2 + 0x15b;
                    q[m9] = q[m9] | 4;
                }
            } else {
                *(s32 *) (o9 + 0xc) = 7;
            }
            o9 = *(u8 **) (s + 0x90);
            f  = (o9 + m9)[0x15b];
            if (!(f & 4)) {
                if (f & 1) {
                    *(s32 *) (o9 + 0xc)                   = 4;
                    *(s32 *) (*(u8 **) (s + 0x90) + 0x18) = 0x1e;
                } else {
                    (*(u8 **) (o9 + 0x1b0))[0xa0] = 1;
                }
                Fade(0x6d0);
            }
            func_0201661c(s, data_ov010_02152a5c, data_ov010_02152af4[4], 0);
            SetAnim(s, 0xb);
            return;
        }
        case 10:
            if ((*(u16 *) (s + 0x84))-- != 0) {
                return;
            }
            SetAnim(s, 0);
            *(s32 *) (*(u8 **) (s + 0x90) + 0xc) = 7;
            return;
        case 11:
            if (Done(s) == 0) {
                return;
            }
            SetAnim(s, 0);
            *(u32 *) (s + 4) = *(u32 *) (s + 4) & ~1;
            return;
    }
}
