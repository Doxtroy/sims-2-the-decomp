/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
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
    u8 p[0x24];
    W f24;
    W f28;
    s32 f2c;
} Obj;
typedef struct {
    u8 p[0x28];
    void *f28;
    void *f2c;
} Cam;

extern C16 data_02131a84;
extern C16 data_02131a88;
extern s32 data_027e0000;
extern u8 data_027e00fc[];
extern Cam data_0213a278;
extern W data_027e1104;

extern "C" {
void func_02050598(void);
void func_02050448(void);
void func_0203cfb0(s32);
void func_02051b80(C16);
void func_0203d208(s32, C16);
void func_0203cd00(C16 *);
void func_0205077c(s32, s32, s32, s32, s32);
void func_020488d8(Cam *, W, s32);
void func_0204891c(Cam *, W, s32);
void func_02048960(Cam *, W);
void func_020483e8(Cam *);
void func_0203e23c(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void func_020d544c(s32);

static inline void Show(s32 id) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    func_0203e23c(1, id, 0, 0, 0, 0x100, p, q, 0);
}

void func_02054f00(Obj *o) {
    struct {
        C16 b;
        C16 c;
        C16 d;
    } f;

    func_02050598();
    func_02050448();
    f.b = data_02131a84;
    func_0203cfb0(3);
    f.c = f.b;
    f.c.v |= 0x80;
    f.c.v &= ~0xc000;
    func_02051b80(f.c);
    func_0203d208(3, f.b);
    func_0203cd00(&f.c);
    func_0205077c(0x23, 0x24, 6, 0x25, 0);
    o->f28            = W(0x1000);
    o->f24            = W(0);
    o->f2c            = 0;
    data_0213a278.f28 = data_027e00fc;
    data_0213a278.f2c = (u8 *) 0x4000030 + (data_027e0000 << 12);
    func_020488d8(&data_0213a278, data_027e1104, 0);
    func_0204891c(&data_0213a278, W(0), 0);
    func_02048960(&data_0213a278, W(0x60000));
    func_020483e8(&data_0213a278);
    f.d = data_02131a88;
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_0203cfb0(0);
    func_0203d208(1, f.d);
    Show(0xbd3);
    if (data_027e0000 == 0) {
        data_027e0000 = 1;
    } else {
        data_027e0000 = 0;
    }
    func_020d544c(0x17);
}
}
