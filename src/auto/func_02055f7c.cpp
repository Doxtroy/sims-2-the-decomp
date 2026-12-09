/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
struct W {
    s32 v;
    W() {}
    W(s32 x) :
        v(x) {}
    W &operator=(W b) {
        v = b.v;
        return *this;
    }
};
typedef struct {
    u8 p[4];
    u32 f4;
} Sub;
typedef struct {
    u8 p[8];
    Sub *s;
    W fc;
    W f10;
    s32 f14;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern C16 data_0211e818;
extern s32 data_027e0000;
extern u8 data_027e00fc[];
extern Cam data_0213a278;
extern W data_027e1104;

extern "C" {
void func_02050598(void);
void func_02050448(void);
void func_02051b80(C16);
void func_0203d208(s32, C16);
void func_0203cd00(C16 *);
void func_020488d8(Cam *, W, s32);
void func_0204891c(Cam *, W, s32);
void func_02048960(Cam *, W);
void func_020483e8(Cam *);
void func_0203d078(s32);

void func_02055f7c(Obj *o) {
    struct {
        C16 c;
        C16 b;
    } f;

    func_02050598();
    func_02050448();
    f.b = data_0211e818;
    f.c = f.b;
    f.c.v |= 0x80;
    f.c.v &= ~0xc000;
    func_02051b80(f.c);
    func_0203d208(3, f.b);
    func_0203cd00(&f.c);
    o->f10            = W(0x1000);
    o->fc             = W(0);
    o->f14            = 0;
    data_0213a278.f28 = data_027e00fc;
    data_0213a278.f2c = (u8 *) 0x4000030 + (data_027e0000 << 12);
    func_020488d8(&data_0213a278, data_027e1104, 0);
    func_0204891c(&data_0213a278, W(0), 0);
    func_02048960(&data_0213a278, W(0x4c000));
    func_020483e8(&data_0213a278);
    *(volatile u16 *) 0x4001048 = 0x3f;
    *(volatile u16 *) 0x400104a = 0x37;
    *(volatile u16 *) 0x4001040 = 0x31f7;
    *(volatile u16 *) 0x4001044 = 0x22b8;
    *(volatile u32 *) 0x4001000 |= 0x2000;
    func_0203d078(0);
    o->s->f4 |= 1;
}
}
