/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;
typedef struct {
    u16 a;
} S16;
typedef struct {
    u16 a, b, c;
} T6;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 c, at;
} Ch;
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e;
    void *f;
    void *g;
} Job;

void func_020d86b4(s32);
void func_0203cb90(s32, s32);
void func_020a86ac(u8 *, s32, s32);
void func_020a8a04(u8 *, s32);
void func_0203c578(s32, s32, s32, s32, s32, s32, s32);
void func_02051b08(S16);
void func_020519d8(s32, s32, s32);
s32 func_020521e0(u16);
s32 func_020515f4(s32, s32, s32, s32, s32, s32);
void func_0204630c(s32, s32, s32);
s32 func_02101c38(Job *);
s32 func_020512c0(s32, s32, s32, s32, s32);
void func_020a85c0(void);
extern u16 data_02125420;
extern u8 data_02134de4[];
extern A16 data_02125450[];
extern A16 data_0212549c[];
extern u8 data_02134da4[];

static inline void Reset(u8 *arg0) {
    u8 *p;
    s32 i;
    *(u8 **) (*(u8 **) (arg0 + 0x99c) + 0x14) = *(u8 **) (*(u8 **) (arg0 + 0x9a8) + 0x10);
    *(u16 *) (arg0 + 0x8e0)                   = **(u8 **) (*(u8 **) (arg0 + 0x99c) + 0x14) + 1;
    p                                         = *(u8 **) (arg0 + 0x99c);
    *(u8 **) (p + 0x14)                       = *(u8 **) (p + 0x14) + 1;
    arg0[0x8e6]                               = 0;
    arg0[0x8e9]                               = 0;
    i                                         = 0;
    do {
        p        = arg0 + i;
        p[0xa60] = 0xd;
        i++;
        p[0x8e3] = 0xd;
    } while (i < 3);
    arg0[0xa52] = arg0[0xa52] & ~0x50;
    arg0[0xa6c] = arg0[0xa6c] | 4;
}

void func_020aa9f0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 old;
    s32 found;
    s32 i;
    s32 n;
    Ch *s;
    s32 j;
    s32 n2;
    Ch *s2;
    s32 za;
    s32 zb;
    s32 k;
    s32 y2;
    s32 i2;
    s32 x2;
    s32 za2;
    s32 zb2;
    s32 r;
    S16 bg;
    T6 tbl;
    Job job;

    old         = arg0[0xa55];
    arg0[0xa55] = arg1;
    switch (arg0[0xa55]) {
        case 0:
            if (old == 1 || old == 2) {
                if (old == 2) {
                    found = 0;
                    func_020d86b4(arg0[0xa5d]);
                    n = *(u16 *) (arg0 + 0xa4c);
                    for (i = 0; i < n; i++) {
                        s = *(Ch **) (arg0 + 0x94c);
                        if (s[i].c != 10) {
                            s[n].c                                                = 10;
                            (*(Ch **) (arg0 + 0x94c))[*(u16 *) (arg0 + 0xa4c)].at = 0;
                            found                                                 = 1;
                            break;
                        }
                    }
                    n2 = *(u16 *) (arg0 + 0xa4e);
                    for (j = 0; j < n2; j++) {
                        s2 = *(Ch **) (arg0 + 0x954);
                        if (s2[j].c != 10) {
                            s2[n2].c                                              = 10;
                            (*(Ch **) (arg0 + 0x954))[*(u16 *) (arg0 + 0xa4e)].at = 0;
                            found                                                 = 1;
                            break;
                        }
                    }
                    if (found == 0) {
                        *(u16 *) (arg0 + 0xa4c) = 0;
                        *(u16 *) (arg0 + 0xa4e) = 0;
                    }
                }
                Reset(arg0);
            } else if (old == 7 || old == 9 || old == 10 || old == 5) {
                func_0203cb90(0, 0);
                func_0203cb90(1, 0);
                if (old == 5) {
                    func_020a86ac(arg0, *(s32 *) (arg0 + 0xa34), *(s32 *) (arg0 + 0xa3c));
                }
            }
            arg0[0xa6c] = arg0[0xa6c] & ~8;
            break;
        case 1:
            switch (old) {
                case 0:
                    func_020a8a04(arg0, 1);
                    break;
                case 4:
                    arg0[0xa55] = 2;
                case 3:
                    func_020a8a04(arg0, 0);
                    break;
            }
            break;
        case 2:
            if (*(s32 *) (arg0 + 8) == 0) {
                *(u16 *) (arg0 + 0xa4c)      = 0;
                (*(u8 **) (arg0 + 0x94c))[0] = 10;
                (*(u8 **) (arg0 + 0x94c))[1] = 0;
            }
            *(u16 *) (arg0 + 0xa4e)      = 0;
            (*(u8 **) (arg0 + 0x954))[0] = 10;
            (*(u8 **) (arg0 + 0x954))[1] = 0;
            *(u16 *) (arg0 + 0x90E)      = *(u16 *) (arg0 + 0x8E0);
            *(u8 *) (arg0 + 0x910)       = *(u8 *) (arg0 + 0x8E2);
            *(P2 *) (arg0 + 0x911)       = *(P2 *) (arg0 + 0x8E3);
            *(u8 *) (arg0 + 0x913)       = *(u8 *) (arg0 + 0x8E5);
            *(s8 *) (arg0 + 0x914)       = *(s8 *) (arg0 + 0x8E6);
            *(u8 *) (arg0 + 0x915)       = *(u8 *) (arg0 + 0x8E7);
            *(u8 *) (arg0 + 0x916)       = *(u8 *) (arg0 + 0x8E8);
            *(u8 *) (arg0 + 0x917)       = *(u8 *) (arg0 + 0x8E9);
            *(u8 *) (arg0 + 0x918)       = *(u8 *) (arg0 + 0x8EA);
            *(u8 *) (arg0 + 0x919)       = *(u8 *) (arg0 + 0x8EB);
            *(u8 *) (arg0 + 0x91A)       = *(u8 *) (arg0 + 0x8EC);
            *(u8 *) (arg0 + 0x91B)       = *(u8 *) (arg0 + 0x8ED);
            *(T32 *) (arg0 + 0x91C)      = *(T32 *) (arg0 + 0x8EE);
            func_020d86b4(0);
            func_020a8a04(arg0, 1);
            break;
        case 3:
        case 4:
            Reset(arg0);
            break;
        case 5:
            arg0[0xa6c] = arg0[0xa6c] | 8;
            func_0203c578(1, 1, 1, 5, 0x11, 0x14, 6);
            func_02051b08(*(S16 *) &data_02125420);
            func_020519d8(3, 0, 0);
            func_020515f4(1, 0x30, 0x90, 0x90, func_020521e0(0x6e4), 0);
            func_0204630c(*(s32 *) (arg0 + 0xa3c), 0, 0x14000);
            arg0[0xa6c] = arg0[0xa6c] & ~2;
            job.a       = 3;
            job.b       = *(s32 *) (arg0 + 0xa3c);
            job.c       = 0x14000;
            job.d       = 0x105d;
            job.e       = 0;
            job.f       = func_020a85c0;
            job.g       = arg0;
            func_02101c38(&job);
            break;
        case 6:
            arg0[0xa6c] = arg0[0xa6c] | 8;
            func_0203c578(1, 1, 1, 5, 4, 0x15, 6);
            func_02051b08(*(S16 *) &data_02125420);
            func_020519d8(3, 0, 0);
            func_020515f4(1, 0x30, 0x28, 0xa0, (s32) data_02134de4, 0);
            break;
        case 7:
            func_0203c578(1, 1, 1, 1, 2, 0xd, 0x14);
            func_02051b08(*(S16 *) &data_02125420);
            func_020519d8(0, 0, 0);
            func_020512c0(1, 0xe, 0x16, func_020521e0(0x6e3), 0);
            za = 0;
            zb = 0;
            for (k = 0; k < arg0[0xa6b]; k++) {
                func_020519d8(3, k == 8 ? 3 : za, zb);
                r = func_020521e0(data_02125450[arg0[0xa63 + k]].b);
                func_020512c0(0x19 + k * 0x18, 0x12, 0x24 + k * 0x10, r, 0);
            }
            arg0[0xa5a] = 8;
            arg0[0xa59] = 8;
            arg0[0xa6c] = arg0[0xa6c] | 8;
            break;
        case 8:
            arg0[0xa6c] = arg0[0xa6c] | 8;
            break;
        case 9:
            func_0203c578(1, 1, 1, 1, 1, 0x1e, 0x16);
            func_02051b08(*(S16 *) &data_02125420);
            func_020519d8(3, 0, 0);
            r = func_020515f4(0xa, 0x80, 0x18, 0xd0, func_020521e0(data_0212549c[arg2].a), 1);
            func_020515f4(r, 0x18, 0x30, 0xd0, func_020521e0(data_0212549c[arg2].b), 0);
            arg0[0xa52] = arg0[0xa52] & ~0x80;
            arg0[0xa6c] = arg0[0xa6c] | 8;
            break;
        case 10:
            func_0203c578(1, 1, 1, 5, 9, 0x16, 6);
            bg = *(S16 *) &data_02125420;
            func_02051b08(bg);
            func_020519d8(3, 0, 0);
            func_020512c0(0xa, 0x80, 0x50, func_020521e0(0x6e5), 1);
            y2  = 0x40;
            tbl = *(T6 *) data_02134da4;
            func_02051b08(bg);
            i2  = 0;
            x2  = 0x56;
            za2 = 0;
            zb2 = 0;
            do {
                func_020519d8(3, i2 == 3 ? 3 : za2, zb2);
                r  = func_020521e0(((u16 *) &tbl)[i2]);
                y2 = func_020512c0(y2, x2, 0x60, r, 1);
                x2 += 0x2a;
                i2++;
            } while (i2 < 3);
            arg0[0xa5a] = 3;
            arg0[0xa59] = 3;
            Reset(arg0);
            arg0[0xa52] = arg0[0xa52] & ~0x80;
            arg0[0xa6c] = arg0[0xa6c] | 8;
            break;
    }
}
