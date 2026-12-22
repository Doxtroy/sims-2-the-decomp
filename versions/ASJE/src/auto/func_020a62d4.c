/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u16 a;
} S16;
typedef struct {
    s32 x, y, z;
} V3;

void func_020a53e0(u8 *);
s32 func_0204f688(s32, A16, void *, s32, u32 *);
void func_0203c578(s32, s32, s32, s32, s32, s32, s32);
void func_02051b08(S16);
void func_020519d8(s32, s32, s32);
s32 func_020521e0(u16);
s32 func_020512c0(s32, s32, s32, s32, s32);
void func_020a8b74(void *);
void func_020a8cd0(void *);
void func_020d5880(s32);
void func_020aa9f0(u8 *, s32, s32);
void func_020d8934(void);
void func_020a5d78(u8 *);
s32 func_02101b84(void);
void func_020d40a8(s32, s32);
void func_020d5e44(V3 *);
void func_020d5b7c(V3);
void func_020d5df0(V3 *, s32, s32, s32, s32);
void func_02048090(s32, s32, s32, s32, s32, s32);
void func_020117f8(s32, s32, s32, s32);
void func_020a58e0(u8 *);
void func_020a57fc(u8 *);

extern u16 data_02125420;
typedef struct {
    u16 a, b;
} P16;
extern P16 data_02125450[];
extern u8 data_02125474[];
extern u8 data_021254d0[];
extern u8 data_02125510[];
extern u8 data_02125528[];
extern s32 data_02139e64;
extern s32 data_0213d81c;
extern u8 *data_0213e440;
extern s32 data_027e0000;

static inline void Lock(u8 *o) {
    if ((o[0xa52] & 0x20) == 0) {
        o[0xa52] |= 1;
    }
}

static inline void Unlock(u8 *o) {
    if ((o[0xa52] & 0x20) == 0) {
        if (o[0xa6c] & 1) {
            o[0xa52] &= ~8;
            o[0xa52] = o[0xa52] | 0x20;
            if ((*(volatile u8 *) (o + 0xa52) & 8) == 0) {
                do {
                    func_020d8934();
                } while ((*(volatile u8 *) (o + 0xa52) & 8) == 0);
            }
            o[0xa52] = o[0xa52] & ~0x20;
            o[0xa6c] = o[0xa6c] & ~1;
        }
        o[0xa52] = o[0xa52] & ~1;
    }
}

void func_020a62d4(u8 *arg0) {
    u32 sel;
    u32 sel2;
    V3 v34;
    V3 v40;
    s32 flags;
    s32 v;
    s32 i;
    s32 i2;
    s32 i3;
    s32 za;
    s32 zb;
    s32 c12;
    s32 za2;
    s32 zb2;
    s32 c122;
    s32 za3;
    s32 zb3;
    u32 t;
    s32 a;
    s32 b;
    s32 r;
    s32 mode;
    s32 f4;
    s32 n;
    u8 *q;
    P16 *pe;

    func_020a53e0(arg0);
    if (arg0[0xa55] == 7) {
        if (func_0204f688(data_0213d81c, *(A16 *) (arg0 + 0x8da), data_021254d0, arg0[0xa6b], &sel) == 0) {
            sel = 8;
        }
        flags = arg0[0x8de];
        if (flags & 2) {
            if (sel != 8) {
                arg0[0xa59] = sel;
                arg0[0xa5a] = sel;
                v           = sel;
                func_0203c578(1, 1, 1, 1, 2, 0xd, 0x14);
                func_02051b08(*(S16 *) &data_02125420);
                func_020519d8(0, 0, 0);
                func_020512c0(1, 0xe, 0x16, func_020521e0(0x6e3), 0);
                za  = 0;
                zb  = 0;
                c12 = 0x12;
                for (i = 0; i < arg0[0xa6b]; i++) {
                    func_020519d8(3, i == v ? 3 : za, zb);
                    r = func_020521e0(data_02125450[arg0[0xa63 + i]].b);
                    func_020512c0(0x19 + i * 0x18, c12, 0x24 + i * 0x10, r, 0);
                }
            }
        } else if (flags & 1) {
            if (sel != arg0[0xa5a]) {
                v = arg0[0xa59];
                if (sel != v) {
                    v = 8;
                }
                func_0203c578(1, 1, 1, 1, 2, 0xd, 0x14);
                func_02051b08(*(S16 *) &data_02125420);
                func_020519d8(0, 0, 0);
                func_020512c0(1, 0xe, 0x16, func_020521e0(0x6e3), 0);
                za2  = 0;
                zb2  = 0;
                c122 = 0x12;
                for (i2 = 0; i2 < arg0[0xa6b]; i2++) {
                    func_020519d8(3, i2 == v ? 3 : za2, zb2);
                    r = func_020521e0(data_02125450[arg0[0xa63 + i2]].b);
                    func_020512c0(0x19 + i2 * 0x18, c122, 0x24 + i2 * 0x10, r, 0);
                }
            }
            arg0[0xa5a] = sel;
        } else if (flags & 4) {
            Lock(arg0);
            func_0203c578(1, 1, 1, 1, 2, 0xd, 0x14);
            func_02051b08(*(S16 *) &data_02125420);
            func_020519d8(0, 0, 0);
            func_020512c0(1, 0xe, 0x16, func_020521e0(0x6e3), 0);
            za3 = 0;
            zb3 = 0;
            for (i3 = 0; i3 < arg0[0xa6b]; i3++) {
                func_020519d8(3, i3 == 8 ? 3 : za3, zb3);
                r = func_020521e0(data_02125450[arg0[0xa63 + i3]].b);
                func_020512c0(0x19 + i3 * 0x18, 0x12, 0x24 + i3 * 0x10, r, 0);
            }
            if (sel != 8 && sel == arg0[0xa59]) {
                func_020a8b74(arg0);
                arg0[0xa5c]             = arg0[0xa63 + sel];
                t                       = arg0[0xa5c];
                pe                      = &data_02125450[t];
                *(u16 *) (arg0 + 0x946) = pe->a;
                *(u16 *) (arg0 + 0x948) = pe->b;
                func_020a8cd0(arg0);
                func_020d5880(0x159);
                func_020aa9f0(arg0, 0, 0);
            } else if (func_0204f688(data_0213d81c, *(A16 *) (arg0 + 0x8da), data_02125528, 1, &sel2) != 0) {
                func_020d5880(0x160);
                func_020aa9f0(arg0, 0, 0);
            }
            arg0[0xa59] = 8;
            arg0[0xa5a] = 8;
            Unlock(arg0);
        }
    } else if (arg0[0xa55] == 8) {
        if (arg0[0x8de] & 2) {
            if (func_0204f688(data_0213d81c, *(A16 *) (arg0 + 0x8da), data_02125510, 0x27, &sel) != 0) {
                Lock(arg0);
                if (sel == 4) {
                    func_020aa9f0(arg0, 0, 0);
                } else if (*(s32 *) (arg0 + 8) == 0 || sel == 0 || sel == 1 || sel == 2 || (sel >= 0x1a && sel < 0x27)) {
                    n = data_02125474[sel];
                    if (n < 0xd) {
                        Lock(arg0);
                        func_020d5880(0x15a);
                        Unlock(arg0);
                        func_020aa9f0(arg0, 9, n);
                    }
                }
                Unlock(arg0);
            }
        }
    } else if (arg0[0xa55] == 9) {
        f4 = arg0[0x8de] & 4;
        if ((f4 != 0 && (arg0[0xa52] & 0x80)) || (*(u16 *) (arg0 + 0x8d8) & 0x2fff)) {
            Lock(arg0);
            func_020d5880(0x15a);
            func_020aa9f0(arg0, 0, 0);
            Unlock(arg0);
        } else if (f4 != 0) {
            arg0[0xa52] |= 0x80;
        }
    } else if (arg0[0xa55] == 10) {
        func_020a5d78(arg0);
    } else {
        if (func_0204f688(data_0213d81c, *(A16 *) (arg0 + 0x8da), data_02125510, 0x27, &sel) == 0) {
            sel = 0x27;
        }
        flags = arg0[0x8de];
        if (flags & 2) {
            if ((*(s32 *) (arg0 + 8) == 0 && ((arg0[0xa55] != 5 && sel < 7) || (arg0[0xa55] == 5 && sel == 6))) ||
                (*(s32 *) (arg0 + 8) == 1 && (sel == 0 || sel == 1 || (arg0[0xa55] == 0 && (sel == 4 || sel == 2))))) {
                arg0[0xa57] = sel;
                arg0[0xa58] = sel;
            }
        } else if ((flags & 4) == 0 && arg0[0xa57] != 0x27) {
            arg0[0xa58] = sel;
        }
        f4 = arg0[0x8de] & 4;
        if (f4 != 0 && arg0[0xa55] == 2 && arg0[0xa58] == arg0[0xa57] && arg0[0xa58] <= 1) {
            Lock(arg0);
            func_020aa9f0(arg0, 0, 0);
            if (*(u16 *) (arg0 + 0xa4c) != 0 || *(u16 *) (arg0 + 0xa4e) != 0) {
                func_020aa9f0(arg0, 0xa, 0);
            }
            Unlock(arg0);
        } else {
            mode = arg0[0xa55];
            switch (mode) {
                case 5:
                    Lock(arg0);
                    if (arg0[0xa6c] & 2) {
                        func_02101b84();
                        arg0[0xa6c] &= ~2;
                        func_020aa9f0(arg0, 0, 0);
                    } else if ((arg0[0x8de] & 4) && arg0[0xa58] == arg0[0xa57] && arg0[0xa58] != 0x27 &&
                               func_02101b84() == 0) {
                        arg0[0x8e7] = 5;
                        func_020aa9f0(arg0, 0, 0);
                    }
                    Unlock(arg0);
                    break;
                case 6:
                    break;
                default:
                    if (f4 != 0 && arg0[0xa58] == arg0[0xa57]) {
                        switch (arg0[0xa58]) {
                            case 0:
                                if (mode != 0) {
                                    if (mode == 1) {
                                        Lock(arg0);
                                        func_020aa9f0(arg0, 0, 0);
                                        Unlock(arg0);
                                    }
                                } else {
                                    Lock(arg0);
                                    func_020aa9f0(arg0, 1, 0);
                                    Unlock(arg0);
                                }
                                break;
                            case 1:
                                if (mode == 0) {
                                    Lock(arg0);
                                    func_020aa9f0(arg0, 2, 0);
                                    Unlock(arg0);
                                }
                                break;
                            case 6:
                                if (mode == 0) {
                                    Lock(arg0);
                                    func_020aa9f0(arg0, 5, 0);
                                    Unlock(arg0);
                                }
                                break;
                            case 5:
                                if (mode == 0) {
                                    Lock(arg0);
                                    pe                      = &data_02125450[arg0[0xa5c]];
                                    *(u16 *) (arg0 + 0x946) = pe->a;
                                    *(u16 *) (arg0 + 0x948) = pe->b;
                                    arg0[0x8ec]             = arg0[0xa5b];
                                    arg0[0x8e2]             = 0xff;
                                    arg0[0x8e7]             = 1;
                                    arg0[0x8ea]             = 0xd;
                                    arg0[0x8eb]             = 0;
                                    arg0[0x8ed]             = 0;
                                    func_020d40a8((*(u8 **) (arg0 + 0x99c))[0x3b], arg0[0x8ec]);
                                    t = arg0[0x8ea];
                                    if (t < 0xd) {
                                        b = t * t * 0x2c + 0x200;
                                        a = 3;
                                    } else if (t > 0xd) {
                                        b = (t - 0xc) * 0x64;
                                        a = 4;
                                    } else {
                                        func_020d5e44(&v34);
                                        func_020d5b7c(v34);
                                        goto unlock5;
                                    }
                                    func_020d5df0(&v40, a, 0x8000, b, arg0[0x8eb] + 1);
                                    func_020d5b7c(v40);
                                unlock5:
                                    Unlock(arg0);
                                }
                                break;
                            case 3:
                                if (mode == 0) {
                                    Lock(arg0);
                                    func_020d5880(0x15a);
                                    Unlock(arg0);
                                    func_020aa9f0(arg0, 7, 0);
                                }
                                break;
                            case 4:
                                if (mode == 0) {
                                    func_020aa9f0(arg0, 8, 0);
                                }
                                break;
                            case 2:
                                if (mode == 0) {
                                    q = *(u8 **) (data_02139e64 + 0xda8);
                                    if ((q != NULL ? *(s32 *) (q + 4) : 0x32) == 2) {
                                        func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
                                        if (data_027e0000 == 0) {
                                            data_027e0000 = 1;
                                        } else {
                                            data_027e0000 = 0;
                                        }
                                        func_020117f8(*(s32 *) (data_0213e440 + 0xf8), 2, 0, 0);
                                        if (data_027e0000 == 0) {
                                            data_027e0000 = 1;
                                        } else {
                                            data_027e0000 = 0;
                                        }
                                    }
                                }
                                break;
                        }
                    }
                    break;
            }
        }
        if (arg0[0x8de] & 4) {
            arg0[0xa58] = 0x27;
            arg0[0xa57] = arg0[0xa58];
        }
    }
    func_020a58e0(arg0);
    func_020a57fc(arg0);
}
