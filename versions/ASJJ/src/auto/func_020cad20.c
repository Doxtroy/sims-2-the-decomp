/* compiler: 1.2/sp2p3 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef int s32;
typedef short s16;
extern void func_02046858(s32);
extern void func_0204811c(s32, s32, s32, s32, s32, s32);
extern s32 func_0204ca7c(s32);
extern void func_020c3b84(void *, s32, s32);
extern s32 func_020c40dc(void);
extern void func_020c5738(void);
extern s32 func_020c5d50(s32, s32, s32, s32, s32);
extern s32 func_020c69c4(void);
extern s32 func_020c6d2c(void);
extern void func_020c6d3c(void);
extern void func_020c7c4c(void);
extern void func_020cb2a0(void *);
extern void func_020cbb20(void *);
extern void func_020d54a8(s32);
typedef struct {
    u16 x, y, w, h;
} Rc;
extern Rc data_021274c8[];
extern u8 data_021365f0[];
extern u8 data_02136604[];
extern s32 data_02139a84;
extern u8 *data_0213d43c;
extern u8 *data_0213df5c;
extern s8 data_02141fe4;
extern s32 data_02141ff0;

void func_020cad20(u8 *arg0) {
    s8 idx;
    s32 i;
    u32 x, y;
    u32 *t;
    s32 h;
    s32 r;
    idx = -1;
    if (((u32) (data_0213d43c[0] << 27) >> 31) == 0) {
        return;
    }
    x = *(u16 *) (data_0213d43c + 0x2a);
    y = *(u16 *) (data_0213d43c + 0x2c);
    for (i = 0; i < 5; i++) {
        s32 hit;
        u16 e0 = data_021274c8[i].x;
        u16 e3 = data_021274c8[i].h;
        u16 e2 = data_021274c8[i].w;
        u16 e1 = data_021274c8[i].y;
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
            func_020cb2a0(arg0);
            t    = *(u32 **) (arg0 + 0x70);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x78);
            t[1] = t[1] & ~1;
            func_020d54a8(0x159);
            *(s32 *) (arg0 + 0x24) = 1;
            func_0204811c(data_02139a84, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d54a8(0x159);
            func_020c5738();
            h = func_0204ca7c(0xFFFF);
            do {
                if (func_020c6d2c() == 7) {
                    break;
                }
            } while (func_020c6d2c() != 9);
            if (func_020c6d2c() == 7) {
                func_020cbb20(&data_021365f0);
                r = func_020c69c4();
                func_020cbb20(&data_02136604);
                if (func_020c5d50(4, (u16) h, r, 1, 0) != 0) {
                    data_02141ff0 = 1;
                }
            }
            func_020c3b84((void *) (*(u8 **) ((u8 *) data_0213df5c + 0x4000 + 0x7a4) + 0x424), 0, 0);
            return;
        case 1:
            func_020cb2a0(arg0);
            t    = *(u32 **) (arg0 + 0x60);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x68);
            t[1] = t[1] & ~1;
            func_020d54a8(0x159);
            *(s32 *) (arg0 + 0x24) = 2;
            func_0204811c(data_02139a84, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d54a8(0x159);
            func_020c5738();
            h = func_0204ca7c(0xFFFF);
            do {
                if (func_020c6d2c() == 7) {
                    break;
                }
            } while (func_020c6d2c() != 9);
            if (func_020c6d2c() == 7) {
                func_020cbb20(&data_021365f0);
                r = func_020c69c4();
                func_020cbb20(&data_02136604);
                if (func_020c5d50(4, (u16) h, r, 2, 0) != 0) {
                    data_02141ff0 = 1;
                }
            }
            func_020c3b84((void *) (*(u8 **) ((u8 *) data_0213df5c + 0x4000 + 0x7a4) + 0x424), 1, 0);
            return;
        case 0:
            func_020cb2a0(arg0);
            t    = *(u32 **) (arg0 + 0x50);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x58);
            t[1] = t[1] & ~1;
            func_020d54a8(0x159);
            *(s32 *) (arg0 + 0x24) = 3;
            func_0204811c(data_02139a84, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d54a8(0x159);
            func_020c5738();
            h = func_0204ca7c(0xFFFF);
            do {
                if (func_020c6d2c() == 7) {
                    break;
                }
            } while (func_020c6d2c() != 9);
            if (func_020c6d2c() == 7) {
                func_020cbb20(&data_021365f0);
                r = func_020c69c4();
                func_020cbb20(&data_02136604);
                if (func_020c5d50(4, (u16) h, r, 1, 0) != 0) {
                    data_02141ff0 = 1;
                }
            }
            func_020c3b84((void *) (*(u8 **) ((u8 *) data_0213df5c + 0x4000 + 0x7a4) + 0x424), 2, 0);
            return;
        case 3:
            func_020cb2a0(arg0);
            t    = *(u32 **) (arg0 + 0x80);
            t[1] = t[1] | 1;
            t    = *(u32 **) (arg0 + 0x88);
            t[1] = t[1] & ~1;
            func_020d54a8(0x159);
            *(s32 *) (arg0 + 0x24) = 4;
            func_0204811c(data_02139a84, 0x1E, 1, *(s32 *) (arg0 + 0x24), 1, *(s32 *) (arg0 + 0x38));
            func_020d54a8(0x159);
            return;
        case 4:
            t             = *(u32 **) (arg0 + 0x44);
            t[1]          = t[1] | 1;
            t             = *(u32 **) (arg0 + 0x48);
            t[1]          = t[1] & ~1;
            data_02141fe4 = 1;
            func_020d54a8(0x160);
            func_0204811c(data_02139a84, 0x18, 0, 0, 0, 0);
            func_0204811c(data_02139a84, 0, 1, 0, 0, 0);
            if (*(u32 *) (data_0213df5c + 0x4000 + 0x7a4) == 0) {
                return;
            }
            func_020c6d3c();
            if (func_020c40dc() == 0) {
                func_020c7c4c();
                while (func_020c40dc() == 0) {
                }
            }
            func_02046858(*(s32 *) (data_0213df5c + 0x4000 + 0x7a4));
            *(u32 *) (data_0213df5c + 0x4000 + 0x7a4) = 0;
            return;
        default:
            return;
    }
}
