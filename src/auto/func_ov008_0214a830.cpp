/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 b[16];
} B16;
typedef struct {
    u8 b[2];
} B2;

extern "C" {
void func_02048108(void *, s32, s32, s32, s32, s32);
void func_0205871c(void *, s32, s32, s32, s32, s32);
void func_020648b0(s32);
s32 func_020d59bc(s32);
void func_ov008_0214a478(u8 *);
extern u8 *data_02139e8c;
extern u8 *data_02139fa4;
typedef struct {
    u8 b[0x30];
} Entry;
typedef struct {
    Entry *cur;
    s32 x4;
    Entry e[3];
    u8 used[4];
    s32 curIdx;
    s32 xa0;
    s32 sel;
} Save;
extern Save data_0213d7b0;
extern s32 data_0213e434;
extern s32 data_027e0004;
extern u8 data_ov008_0214b208;
}

struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32 i);
};

extern "C" void func_ov008_0214a830(u8 *arg0) {
    volatile s32 tmp[2];
    u8 *dst;
    u8 *p;
    s32 msg;
    s32 i;
    u8 t;

    i                   = 0;
    t                   = data_02139fa4[0x19];
    data_02139fa4[0x19] = 0;
    if (t != 0) {
        data_027e0004 &= ~0x200000;
        if (data_ov008_0214b208 != 0) {
            msg = 0x97D;
            if (*(s32 *) (data_02139fa4 + 0x14) == 1) {
                data_0213d7b0.used[data_0213d7b0.sel] = arg0[0x6C];
                msg                                   = 0x97E;
                dst                                   = data_0213d7b0.e[data_0213d7b0.sel].b;
                *(s32 *) dst                          = *(s32 *) (arg0 + 0x38);
                tmp[0]                                = *(s32 *) (arg0 + 0x3C);
                *(s32 *) (dst + 4)                    = *(s32 *) (arg0 + 0x3C);
                tmp[1]                                = *(s32 *) (arg0 + 0x40);
                *(s32 *) (dst + 8)                    = *(s32 *) (arg0 + 0x40);
                *(u16 *) (dst + 0xC)                  = *(u16 *) (arg0 + 0x44);
                *(u8 *) (dst + 0xE)                   = *(u8 *) (arg0 + 0x46);
                *(u8 *) (dst + 0xF)                   = *(u8 *) (arg0 + 0x47);
                *(s32 *) (dst + 0x10)                 = *(s32 *) (arg0 + 0x48);
                *(s32 *) (dst + 0x14)                 = *(s32 *) (arg0 + 0x4C);
                *(s32 *) (dst + 0x18)                 = *(s32 *) (arg0 + 0x50);
                *(B16 *) (dst + 0x1C)                 = *(B16 *) (arg0 + 0x54);
                *(u8 *) (dst + 0x2C)                  = *(u8 *) (arg0 + 0x64);
                *(B2 *) (dst + 0x2D)                  = *(B2 *) (arg0 + 0x65);
                *(u8 *) (dst + 0x2F)                  = *(u8 *) (arg0 + 0x67);
                data_0213d7b0.sel                     = *(s32 *) (arg0 + 0x68);
            }
            data_ov008_0214b208 = 0;
            func_0205871c(data_02139fa4, msg, 0x97C, 0, 3, 1);
            return;
        }
        switch (*(s32 *) (data_02139fa4 + 0x14)) {
            case 0:
                func_020648b0(data_0213e434);
                return;
            case 1:
                func_02048108(data_02139fa4, 0xC, 1, 0, 0, 0);
                return;
            case 2:
                if (*(s32 *) (data_02139fa4 + 0xC) != 1) {
                    return;
                }
                func_ov008_0214a478(arg0);
                return;
        }
        return;
    }
    if ((*(u16 *) (data_02139e8c + 6) & 2) || (p = *(u8 **) (arg0 + 0x34), t = p[0x8C], p[0x8C] = 0, t != 0)) {
        func_020d59bc(0x160);
        if (*(s32 *) (arg0 + 4) == 0x1A) {
            func_02048108(data_02139fa4, 0xC, 1, 0, 0, 0);
            return;
        }
        func_02048108(data_02139fa4, 0x18, 0, 0, 0, 0);
        func_02048108(data_02139fa4, 0, 1, 0, 0, 0);
        return;
    }
    for (i = 0; i < 3; i++) {
        p = ((u8 **) (arg0 + 0x28))[i];
        if ((*(s32 *) (p + 4) & 1) == 1) {
            t       = p[0x8C];
            p[0x8C] = 0;
            if (t != 0) {
                func_020d59bc(0x159);
                *(s32 *) (arg0 + 0x70) = i;
                ((V *) arg0)->v5(i);
            }
        }
    }
}
