/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void func_0203c540(void);
void func_020105d0(void *p);
void func_0204ef60(void);
s32 func_02101cc0(void);
void func_0204681c(s32 a);
void func_021023e8(s32 a);
void func_020d5604(s32 a);
void func_020d59bc(s32 a);
void func_02018af8(void *a, s32 b, void *c, s32 d);

typedef struct {
    u8 b[0x34];
} Ent34;

extern s32 data_027e0000;
extern Ent34 data_027e0014[];
extern u8 *data_0213e434;
extern u8 *data_0213e580;

void func_ov017_02149b8c(u8 *arg0) {
    u8 *g;
    u8 *r3;
    u8 *r2;
    s32 r1;
    s32 v;
    u8 *q;
    u8 sp0;

    func_0203c540();
    func_020105d0(&data_027e0014[data_027e0000]);
    func_0204ef60();
    func_02101cc0();
    func_0204681c(*(s32 *) (arg0 + 0x144));
    func_021023e8(0);
    *(s32 *) (data_0213e434 + 0x7c) += *(s32 *) (arg0 + 0x150);
    g                             = data_0213e434;
    r1                            = *(s32 *) (arg0 + 0x150);
    v                             = *(s32 *) (g + 0x2000 + 0xf60);
    v                             = v + r1;
    *(s32 *) (g + 0x2000 + 0xf60) = v;
    r3                            = g + 0x2000;
    v                             = *(volatile s32 *) (r3 + 0xf60);
    r2                            = g + 0x2f60;
    if (v > 0xf423f) {
        *(s32 *) r2 = 0xf423f;
    } else if (v < 0) {
        *(s32 *) r2 = 0;
    }
    if (r1 > 0) {
        *(u8 *) (r2 + 0xc) = 1;
        *(s32 *) (r2 + 4)  = *(s32 *) (r2 + 4) + r1;
        v                  = *(volatile s32 *) (r2 + 4);
        if (v > 0xf423f || v < 0) {
            *(s32 *) (r2 + 4) = 0xf423f;
        }
    } else {
        *(s32 *) (r2 + 8) = *(s32 *) (r2 + 8) - r1;
        v                 = *(volatile s32 *) (r2 + 8);
        if (v > 0xf423f || v < 0) {
            *(s32 *) (r2 + 8) = 0xf423f;
        }
    }
    if (*(s32 *) (arg0 + 0x18c) != 0) {
        func_020d5604(*(s32 *) (arg0 + 0x18c));
        *(s32 *) (arg0 + 0x18c) = 0;
    }
    func_020d59bc(0x115);
    q   = data_0213e580;
    sp0 = 0;
    q   = *(u8 **) (q + 0xf8);
    if (q == NULL) {
        return;
    }
    func_02018af8(q + 0x128, 0x12, &sp0, 2);
}
