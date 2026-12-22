/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef int s32;
typedef short s16;
extern void func_020467cc(s32);
extern void func_02048090(s32, s32, s32, s32, s32, s32);
extern s32 func_0204c9f8(s32);
extern void func_020c3fd4(void *, s32, s32);
extern s32 func_020c452c(void);
extern void func_020c5b88(void);
extern s32 func_020c61a0(s32, s32, s32, s32, s32);
extern s32 func_020c6e14(void);
extern s32 func_020c717c(void);
extern void func_020c718c(void);
extern void func_020c809c(void);
extern void func_020cb67c(void *);
extern void func_020cbef8(void *);
extern void func_020d5880(s32);
typedef struct {
    u16 x, y, w, h;
} Rc;
extern Rc data_02127860[];
extern u8 data_021369c4[];
extern u8 data_021369d8[];
extern s32 data_02139e64;
extern u8 *data_0213d81c;
extern u8 *data_0213e2f4;
extern s8 data_02142384;
extern s32 data_02142390;

void func_020cb0fc(u8 *arg0) {
    s8 idx;
    s32 i;
    u32 x, y;
    u32 *t;
    s32 h;
    s32 r;
    idx = -1;
    if (((u32) (data_0213d81c[0] << 27) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (data_0213d81c + 0x2a);
    y = *(u16 *) (data_0213d81c + 0x2c);
    for (i = 0; i < 5; i++) {
        s32 hit;
        u16 e0 = data_02127860[i].x;
        u16 e3 = data_02127860[i].h;
        u16 e2 = data_02127860[i].w;
        u16 e1 = data_02127860[i].y;
        if (x >= e0 && (s32) x < (s32) (e0 + e2) && y >= e1 && (s32) y < (s32) (e1 + e3)) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit != 0) {
            idx = (s8) (u8) i;
            break;
        }
    }
    switch (idx) {
        case 2:
            func_020cb67c(arg0);
            t    = *(u32 **) (arg0 + 0x70);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x78);
            t[1] = t[1] & ~1;
            func_020d5880(0x159);
            *(s32 *) (arg0 + 0x24) = 1;
            func_02048090(data_02139e64, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d5880(0x159);
            func_020c5b88();
            h = func_0204c9f8(0xFFFF);
            do {
                if (func_020c717c() == 7) {
                    break;
                }
            } while (func_020c717c() != 9);
            if (func_020c717c() == 7) {
                func_020cbef8(&data_021369c4);
                r = func_020c6e14();
                func_020cbef8(&data_021369d8);
                if (func_020c61a0(4, (u16) h, r, 1, 0) != 0) {
                    data_02142390 = 1;
                }
            }
            func_020c3fd4((void *) (*(u8 **) ((u8 *) data_0213e2f4 + 0x4000 + 0x79c) + 0x424), 0, 0);
            return;
        case 1:
            func_020cb67c(arg0);
            t    = *(u32 **) (arg0 + 0x60);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x68);
            t[1] = t[1] & ~1;
            func_020d5880(0x159);
            *(s32 *) (arg0 + 0x24) = 2;
            func_02048090(data_02139e64, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d5880(0x159);
            func_020c5b88();
            h = func_0204c9f8(0xFFFF);
            do {
                if (func_020c717c() == 7) {
                    break;
                }
            } while (func_020c717c() != 9);
            if (func_020c717c() == 7) {
                func_020cbef8(&data_021369c4);
                r = func_020c6e14();
                func_020cbef8(&data_021369d8);
                if (func_020c61a0(4, (u16) h, r, 2, 0) != 0) {
                    data_02142390 = 1;
                }
            }
            func_020c3fd4((void *) (*(u8 **) ((u8 *) data_0213e2f4 + 0x4000 + 0x79c) + 0x424), 1, 0);
            return;
        case 0:
            func_020cb67c(arg0);
            t    = *(u32 **) (arg0 + 0x50);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x58);
            t[1] = t[1] & ~1;
            func_020d5880(0x159);
            *(s32 *) (arg0 + 0x24) = 3;
            func_02048090(data_02139e64, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d5880(0x159);
            func_020c5b88();
            h = func_0204c9f8(0xFFFF);
            do {
                if (func_020c717c() == 7) {
                    break;
                }
            } while (func_020c717c() != 9);
            if (func_020c717c() == 7) {
                func_020cbef8(&data_021369c4);
                r = func_020c6e14();
                func_020cbef8(&data_021369d8);
                if (func_020c61a0(4, (u16) h, r, 1, 0) != 0) {
                    data_02142390 = 1;
                }
            }
            func_020c3fd4((void *) (*(u8 **) ((u8 *) data_0213e2f4 + 0x4000 + 0x79c) + 0x424), 2, 0);
            return;
        case 3:
            func_020cb67c(arg0);
            t    = *(u32 **) (arg0 + 0x80);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x88);
            t[1] = t[1] & ~1;
            func_020d5880(0x159);
            *(s32 *) (arg0 + 0x24) = 4;
            func_02048090(data_02139e64, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d5880(0x159);
            return;
        case 4:
            t             = *(u32 **) (arg0 + 0x44);
            t[1]          = t[1] | 1;
            t             = *(u32 **) (arg0 + 0x48);
            t[1]          = t[1] & ~1;
            data_02142384 = 1;
            func_020d5880(0x160);
            func_02048090(data_02139e64, 0x18, 0, 0, 0, 0);
            func_02048090(data_02139e64, 0, 1, 0, 0, 0);
            if (*(u32 *) (data_0213e2f4 + 0x4000 + 0x79c) == 0) {
                return;
            }
            func_020c718c();
            if (func_020c452c() == 0) {
                func_020c809c();
                while (func_020c452c() == 0) {
                }
            }
            func_020467cc(*(s32 *) (data_0213e2f4 + 0x4000 + 0x79c));
            *(u32 *) (data_0213e2f4 + 0x4000 + 0x79c) = 0;
            return;
        default:
            return;
    }
}
