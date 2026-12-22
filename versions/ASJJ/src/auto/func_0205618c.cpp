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

extern C16 data_0211e344;
extern s32 data_027e0000;
extern u8 data_027e00fc[];
extern Cam data_02139d58;
extern W data_027e1104;

extern "C" {
void func_02050534(void);
void func_020503e4(void);
void func_02051dbc(C16);
void func_0203d23c(s32, C16);
void func_0203cd34(C16 *);
void func_020488ec(Cam *, W, s32);
void func_02048930(Cam *, W, s32);
void func_02048974(Cam *, W);
void func_020483fc(Cam *);
void func_0203d0ac(s32);

void func_0205618c(Obj *o) {
    struct {
        C16 c;
        C16 b;
    } f;

    func_02050534();
    func_020503e4();
    f.b = data_0211e344;
    f.c = f.b;
    f.c.v |= 0x80;
    f.c.v &= ~0xc000;
    func_02051dbc(f.c);
    func_0203d23c(3, f.b);
    func_0203cd34(&f.c);
    o->f10            = W(0x1000);
    o->fc             = W(0);
    o->f14            = 0;
    data_02139d58.f28 = data_027e00fc;
    data_02139d58.f2c = (u8 *) 0x4000030 + (data_027e0000 << 12);
    func_020488ec(&data_02139d58, data_027e1104, 0);
    func_02048930(&data_02139d58, W(0), 0);
    func_02048974(&data_02139d58, W(0x4c000));
    func_020483fc(&data_02139d58);
    *(volatile u16 *) 0x4001048 = 0x3f;
    *(volatile u16 *) 0x400104a = 0x37;
    *(volatile u16 *) 0x4001040 = 0x31f7;
    *(volatile u16 *) 0x4001044 = 0x22b8;
    *(volatile u32 *) 0x4001000 |= 0x2000;
    func_0203d0ac(0);
    o->s->f4 |= 1;
}
}
