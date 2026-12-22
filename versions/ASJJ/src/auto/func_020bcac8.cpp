/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Color {
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
    Color() {}
    void Init() {
        *(u16 *) this = 0xffff;
    }
    Color &operator=(const Color &c) {
        *(u16 *) this = *(const u16 *) &c;
        return *this;
    }
    Color(int r_, int g_, int b_) {
        r = r_;
        g = g_;
        b = b_;
        a = 0;
    }
};

struct Light {
    s32 x, y, z;
    Color color;
    u8 enabled;
    u8 pad;
    void Init() {
        x = 0;
        y = 0;
        z = 0;
        color.Init();
    }
};

struct Obj {
    u8 base[0x1b0];
    Color colors[8];
    Light lights[4];
    u8 pad200[0x780 - 0x200];
    u32 f780;
    u16 f784;
    u16 f786;
    u16 f788;
    u16 f78a;
    u16 f78c;
};

extern "C" {
extern s32 data_027e1124;
extern Obj *data_0213f4b4;
void *func_020bdd2c(void *);

Obj *func_020bcac8(Obj *o) {
    Color *c;
    Light *l;
    int i;

    func_020bdd2c(o);
    c = o->colors;
    do {
        c->Init();
    } while (++c != (Color *) o->lights);
    l = o->lights;
    do {
        l->Init();
    } while (++l != (Light *) o->pad200);
    data_0213f4b4 = o;
    for (i = 0; i < 8; i++) {
        o->colors[0] = Color(31, 31, 31);
    }
    o->colors[0]         = Color(31, 0, 0);
    o->colors[1]         = Color(0, 31, 0);
    o->colors[2]         = Color(0, 0, 31);
    o->lights[0].color   = Color(31, 0, 0);
    o->lights[0].x       = data_027e1124;
    o->lights[0].y       = -0xfff;
    o->lights[0].z       = data_027e1124;
    o->lights[0].enabled = 1;
    o->lights[1].color   = Color(0, 31, 0);
    o->lights[1].x       = data_027e1124;
    o->lights[1].y       = data_027e1124;
    o->lights[1].z       = 0xfff;
    o->lights[1].enabled = 1;
    o->lights[2].color   = Color(0, 0, 31);
    o->lights[2].x       = -0xb50;
    o->lights[2].y       = data_027e1124;
    o->lights[2].z       = -0xb50;
    o->lights[2].enabled = 1;
    o->lights[3].color   = Color(31, 31, 4);
    o->lights[3].x       = 0xb50;
    o->lights[3].y       = data_027e1124;
    o->lights[3].z       = -0xb50;
    o->lights[3].enabled = 1;
    o->f786              = 0;
    o->f786 &= ~8;
    o->f784 = 0;
    o->f788 = 0;
    o->f780 = 0;
    o->f78a = 0x1f;
    o->f78c = 0;
    return o;
}
}
