/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[4];
} P8;
typedef struct {
    u16 h[6];
} H6;
typedef struct {
    u8 icon, on, col;
} Item;
typedef struct Ctl {
    u32 w[0x16];
} Ctl;
typedef struct Arr {
    Ctl *c[12];
} Arr;
typedef struct Info {
    u8 pad[0x24];
    struct {
        u8 a, b;
    } bt[0x12];
    s32 sim[11];
    u16 f74;
    u16 f76;
} Info;
typedef struct Obj {
    u32 vt;
    Info *info;
    Arr *arr;
    u8 pad[0x2c];
    u16 f38;
    u16 f3a;
    u16 f3c;
    u16 f3e;
} Obj;

s32 func_ov003_0214a3cc(void *a, s32 b, u8 *c, s32 d, s32 e, s32 f);
s32 func_0200e410(s32 a);
void func_ov003_0214a104(void *a, s32 b);
s32 func_0200df7c(s32 a, s32 b);
void func_ov003_0214a280(void *a, s32 b);
extern u8 data_ov003_02150978;
extern u16 data_ov003_02150980;
extern u16 data_ov003_0215098c;
extern u8 data_ov003_0214f8b8[][3];

s32 func_ov003_0214c92c(Obj *arg0, s32 arg1, s32 arg2) {
    P8 buf;
    volatile s32 fr[8];
    H6 ca;
    H6 cb;
    s32 res;
    s32 r;
    s32 id;
    s32 v1;
    s32 v2;
    u16 col;

    res = 0;
    buf = *(P8 *) &data_ov003_02150978;
    ca  = *(H6 *) &data_ov003_02150980;
    cb  = *(H6 *) &data_ov003_0215098c;
    if (arg1 != 0) {
        v1                       = buf.p[arg2].x << 12;
        fr[0]                    = v1;
        fr[4]                    = v1;
        arg0->arr->c[1]->w[0x14] = v1;
        v2                       = buf.p[arg2].y << 12;
        fr[1]                    = v2;
        fr[5]                    = v2;
        arg0->arr->c[1]->w[0x15] = v2;
        arg0->arr->c[1]->w[1] |= 1;
        return 1;
    }
    r = func_ov003_0214a3cc(arg0->info, 4, (u8 *) &buf, 0x30, 0x38, 1);
    if (r != -1) {
        arg0->f3a                         = r;
        arg0->f3e                         = arg0->f3a;
        arg0->info->bt[arg0->info->f76].a = arg0->f3e;
        arg0->info->bt[arg0->info->f76].b = arg0->f38;
        if (arg0->f3a > 1) {
            arg0->f3a = arg0->f3a + 7;
        }
        arg0->f3a = arg0->f3a + arg0->f38;
        arg0->f3c = data_ov003_0214f8b8[arg0->f3a][0];
        if (((Item *) data_ov003_0214f8b8)[arg0->f3a].on != 0xff) {
            col = ca.h[((Item *) data_ov003_0214f8b8[arg0->f3a])->col - 1];
            if (arg0->info->f76 == 1) {
                col = cb.h[((Item *) data_ov003_0214f8b8[arg0->f3a])->col - 1];
            }
            if (col != func_0200e410(arg0->info->sim[*(u16 *) ((u8 *) arg0->info + 0x76)])) {
                func_ov003_0214a104(arg0->info, col);
            }
        } else {
            func_ov003_0214a104(arg0->info, 0xffff);
        }
        id = func_0200df7c(arg0->info->sim[arg0->info->f76], 0);
        if (arg0->f3c != id) {
            func_ov003_0214a280(arg0->info, arg0->f3c);
        }
        v1                       = buf.p[r].x << 12;
        fr[2]                    = v1;
        fr[6]                    = v1;
        arg0->arr->c[1]->w[0x14] = v1;
        v2                       = buf.p[r].y << 12;
        fr[3]                    = v2;
        fr[7]                    = v2;
        arg0->arr->c[1]->w[0x15] = v2;
        arg0->arr->c[1]->w[1] |= 1;
        res = 1;
    }
    return res;
}
