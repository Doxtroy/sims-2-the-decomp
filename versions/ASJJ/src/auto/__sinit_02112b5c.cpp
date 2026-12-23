/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

struct Vec3 {
    s32 x, y, z;
};

struct Rgb {
    u16 r : 5, g : 5, b : 5, a : 1;
    Rgb(int r_, int g_, int b_) {
        r = r_;
        g = g_;
        b = b_;
        a = 0;
    }
};

struct Light {
    Rgb color;
    Vec3 dir;
};

struct LightSet {
    u8 count;
    Rgb diffuse;
    Rgb ambient;
    Light light[3];
};

extern "C" {
Vec3 func_02015330(const Fx32 &, const Fx32 &, const Fx32 &); /* Vec3 constructor */
void func_02047ba8(s32 *);                                    /* Fx32 constructor (empty) */
void func_02085e88(Vec3 *, const Vec3 *);                     /* Vec3 assignment */
extern LightSet data_0213288c;
extern LightSet data_021328c4;
extern LightSet data_021328fc;
extern LightSet data_02132934;
extern LightSet data_0213296c;
extern LightSet data_021329a4;
extern LightSet data_021329dc;
extern LightSet data_02132a14;
extern LightSet data_02132a4c;
extern LightSet data_02132a84;
extern LightSet data_02132abc;
extern LightSet data_02132af4;
extern LightSet data_02132b2c;
extern LightSet data_02132b64;
extern LightSet data_02132b9c;
extern LightSet data_02132bd4;
extern LightSet data_02132c0c[8];
}

static inline void CopyDir(Vec3 *dst, const Vec3 &src) {
    func_02047ba8(&dst->x);
    func_02047ba8(&dst->y);
    func_02047ba8(&dst->z);
    func_02085e88(dst, &src);
}

extern "C" {
#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112b5c(void) {
    data_0213288c.diffuse        = Rgb(3, 3, 3);
    data_0213288c.ambient        = Rgb(0, 0, 0);
    data_0213288c.light[0].color = Rgb(21, 20, 19);
    {
        Fx32 z(-3686), y(-1638), x(1228);
        CopyDir(&data_0213288c.light[0].dir, func_02015330(x, y, z));
    }
    data_0213288c.light[1].color = Rgb(20, 20, 20);
    {
        Fx32 z(2457), y(-1638), x(2457);
        CopyDir(&data_0213288c.light[1].dir, func_02015330(x, y, z));
    }
    data_0213288c.light[2].color = Rgb(17, 17, 19);
    {
        Fx32 z(1638), y(-1638), x(-2867);
        CopyDir(&data_0213288c.light[2].dir, func_02015330(x, y, z));
    }

    data_02132bd4.diffuse        = Rgb(3, 2, 2);
    data_02132bd4.ambient        = Rgb(0, 0, 0);
    data_02132bd4.light[0].color = Rgb(24, 24, 24);
    {
        Fx32 z(3276), y(-2088), x(1351);
        CopyDir(&data_02132bd4.light[0].dir, func_02015330(x, y, z));
    }
    data_02132bd4.light[1].color = Rgb(17, 17, 17);
    {
        Fx32 z(1802), y(-2744), x(-2457);
        CopyDir(&data_02132bd4.light[1].dir, func_02015330(x, y, z));
    }
    data_02132bd4.light[2].color = Rgb(16, 16, 16);
    {
        Fx32 z(-3276), y(-2048), x(1187);
        CopyDir(&data_02132bd4.light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[0].diffuse        = Rgb(2, 3, 4);
    data_02132c0c[0].ambient        = Rgb(1, 2, 3);
    data_02132c0c[0].light[0].color = Rgb(4, 8, 10);
    {
        Fx32 z(-942), y(2334), x(3194);
        CopyDir(&data_02132c0c[0].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[0].light[1].color = Rgb(18, 23, 30);
    {
        Fx32 z(3891), y(-1024), x(573);
        CopyDir(&data_02132c0c[0].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[0].light[2].color = Rgb(9, 11, 13);
    {
        Fx32 z(-3112), y(-1884), x(-1884);
        CopyDir(&data_02132c0c[0].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[1].diffuse        = Rgb(2, 3, 4);
    data_02132c0c[1].ambient        = Rgb(1, 2, 3);
    data_02132c0c[1].light[0].color = Rgb(5, 9, 11);
    {
        Fx32 z(-942), y(2334), x(3194);
        CopyDir(&data_02132c0c[1].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[1].light[1].color = Rgb(19, 24, 30);
    {
        Fx32 z(3891), y(-1024), x(573);
        CopyDir(&data_02132c0c[1].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[1].light[2].color = Rgb(10, 12, 14);
    {
        Fx32 z(-3112), y(-1884), x(-1884);
        CopyDir(&data_02132c0c[1].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[2].diffuse        = Rgb(1, 2, 3);
    data_02132c0c[2].ambient        = Rgb(15, 18, 21);
    data_02132c0c[2].light[0].color = Rgb(31, 31, 31);
    {
        Fx32 z(3522), y(-2048), x(1966);
        CopyDir(&data_02132c0c[2].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[2].light[1].color = Rgb(12, 20, 22);
    {
        Fx32 z(819), y(-409), x(-2867);
        CopyDir(&data_02132c0c[2].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[2].light[2].color = Rgb(16, 20, 24);
    {
        Fx32 z(-3112), y(-1884), x(1843);
        CopyDir(&data_02132c0c[2].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[3].diffuse        = Rgb(3, 2, 3);
    data_02132c0c[3].ambient        = Rgb(15, 18, 21);
    data_02132c0c[3].light[0].color = Rgb(31, 31, 31);
    {
        Fx32 z(1638), y(-1228), x(368);
        CopyDir(&data_02132c0c[3].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[3].light[1].color = Rgb(13, 16, 18);
    {
        Fx32 z(-573), y(-2334), x(-3276);
        CopyDir(&data_02132c0c[3].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[3].light[2].color = Rgb(19, 28, 28);
    {
        Fx32 z(-3112), y(-1884), x(1843);
        CopyDir(&data_02132c0c[3].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[4].diffuse        = Rgb(4, 3, 4);
    data_02132c0c[4].ambient        = Rgb(24, 24, 23);
    data_02132c0c[4].light[0].color = Rgb(31, 31, 30);
    {
        Fx32 z(3072), y(-2580), x(778);
        CopyDir(&data_02132c0c[4].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[4].light[1].color = Rgb(14, 14, 16);
    {
        Fx32 z(-819), y(-2088), x(-3399);
        CopyDir(&data_02132c0c[4].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[4].light[2].color = Rgb(31, 31, 30);
    {
        Fx32 z(-3112), y(-1884), x(1843);
        CopyDir(&data_02132c0c[4].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[5].diffuse        = Rgb(4, 3, 4);
    data_02132c0c[5].ambient        = Rgb(24, 24, 23);
    data_02132c0c[5].light[0].color = Rgb(31, 30, 29);
    {
        Fx32 z(2048), y(-1638), x(2048);
        CopyDir(&data_02132c0c[5].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[5].light[1].color = Rgb(16, 16, 16);
    {
        Fx32 z(409), y(-819), x(-3645);
        CopyDir(&data_02132c0c[5].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[5].light[2].color = Rgb(31, 30, 27);
    {
        Fx32 z(-3276), y(-1884), x(1433);
        CopyDir(&data_02132c0c[5].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[6].diffuse        = Rgb(6, 5, 4);
    data_02132c0c[6].ambient        = Rgb(29, 25, 20);
    data_02132c0c[6].light[0].color = Rgb(31, 26, 22);
    {
        Fx32 z(696), y(-819), x(3932);
        CopyDir(&data_02132c0c[6].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[6].light[1].color = Rgb(26, 24, 20);
    {
        Fx32 z(3768), y(1146), x(-1024);
        CopyDir(&data_02132c0c[6].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[6].light[2].color = Rgb(25, 24, 26);
    {
        Fx32 z(-3317), y(-1884), x(-1515);
        CopyDir(&data_02132c0c[6].light[2].dir, func_02015330(x, y, z));
    }

    data_02132c0c[7].diffuse        = Rgb(2, 3, 4);
    data_02132c0c[7].ambient        = Rgb(1, 2, 3);
    data_02132c0c[7].light[0].color = Rgb(5, 9, 11);
    {
        Fx32 z(-942), y(2334), x(3194);
        CopyDir(&data_02132c0c[7].light[0].dir, func_02015330(x, y, z));
    }
    data_02132c0c[7].light[1].color = Rgb(20, 25, 30);
    {
        Fx32 z(3891), y(-1024), x(573);
        CopyDir(&data_02132c0c[7].light[1].dir, func_02015330(x, y, z));
    }
    data_02132c0c[7].light[2].color = Rgb(10, 12, 14);
    {
        Fx32 z(-3112), y(-1884), x(-1884);
        CopyDir(&data_02132c0c[7].light[2].dir, func_02015330(x, y, z));
    }

    data_02132b64.diffuse        = Rgb(1, 1, 1);
    data_02132b64.ambient        = Rgb(0, 0, 0);
    data_02132b64.light[0].color = Rgb(16, 12, 12);
    {
        Fx32 z(2867), y(-2048), x(2048);
        CopyDir(&data_02132b64.light[0].dir, func_02015330(x, y, z));
    }
    data_02132b64.light[1].color = Rgb(12, 12, 16);
    {
        Fx32 z(2867), y(-2048), x(-2048);
        CopyDir(&data_02132b64.light[1].dir, func_02015330(x, y, z));
    }
    data_02132b64.light[2].color = Rgb(18, 18, 18);
    {
        Fx32 z(-3276), y(-2867), x(286);
        CopyDir(&data_02132b64.light[2].dir, func_02015330(x, y, z));
    }

    data_02132b2c.diffuse        = Rgb(2, 2, 2);
    data_02132b2c.ambient        = Rgb(0, 0, 0);
    data_02132b2c.light[0].color = Rgb(31, 31, 31);
    {
        Fx32 z(3153), y(-2580), x(0);
        CopyDir(&data_02132b2c.light[0].dir, func_02015330(x, y, z));
    }
    data_02132b2c.light[1].color = Rgb(31, 28, 24);
    {
        Fx32 z(-2744), y(-2416), x(-1802);
        CopyDir(&data_02132b2c.light[1].dir, func_02015330(x, y, z));
    }
    data_02132b2c.light[2].color = Rgb(31, 27, 21);
    {
        Fx32 z(-1884), y(-2580), x(2539);
        CopyDir(&data_02132b2c.light[2].dir, func_02015330(x, y, z));
    }

    data_02132af4.diffuse        = Rgb(3, 2, 2);
    data_02132af4.ambient        = Rgb(0, 0, 0);
    data_02132af4.light[0].color = Rgb(31, 30, 29);
    {
        Fx32 z(2908), y(-1925), x(2129);
        CopyDir(&data_02132af4.light[0].dir, func_02015330(x, y, z));
    }
    data_02132af4.light[1].color = Rgb(28, 28, 28);
    {
        Fx32 z(-2867), y(-1761), x(-2334);
        CopyDir(&data_02132af4.light[1].dir, func_02015330(x, y, z));
    }
    data_02132af4.light[2].color = Rgb(31, 31, 21);
    {
        Fx32 z(-2908), y(-2908), x(-409);
        CopyDir(&data_02132af4.light[2].dir, func_02015330(x, y, z));
    }

    data_02132abc.diffuse        = Rgb(3, 3, 3);
    data_02132abc.ambient        = Rgb(0, 0, 0);
    data_02132abc.light[0].color = Rgb(27, 25, 29);
    {
        Fx32 z(-2539), y(-1884), x(2580);
        CopyDir(&data_02132abc.light[0].dir, func_02015330(x, y, z));
    }
    data_02132abc.light[1].color = Rgb(27, 25, 19);
    {
        Fx32 z(2867), y(-1761), x(2293);
        CopyDir(&data_02132abc.light[1].dir, func_02015330(x, y, z));
    }
    data_02132abc.light[2].color = Rgb(19, 27, 26);
    {
        Fx32 z(819), y(-1884), x(-3522);
        CopyDir(&data_02132abc.light[2].dir, func_02015330(x, y, z));
    }

    data_02132a84.diffuse        = Rgb(1, 1, 1);
    data_02132a84.ambient        = Rgb(0, 0, 0);
    data_02132a84.light[0].color = Rgb(15, 29, 31);
    {
        Fx32 z(-1392), y(-1884), x(-3317);
        CopyDir(&data_02132a84.light[0].dir, func_02015330(x, y, z));
    }
    data_02132a84.light[1].color = Rgb(20, 19, 18);
    {
        Fx32 z(-2744), y(-1761), x(2457);
        CopyDir(&data_02132a84.light[1].dir, func_02015330(x, y, z));
    }
    data_02132a84.light[2].color = Rgb(16, 18, 13);
    {
        Fx32 z(2990), y(-1884), x(2048);
        CopyDir(&data_02132a84.light[2].dir, func_02015330(x, y, z));
    }

    data_02132a4c.diffuse        = Rgb(2, 2, 2);
    data_02132a4c.ambient        = Rgb(0, 0, 0);
    data_02132a4c.light[0].color = Rgb(21, 21, 21);
    {
        Fx32 z(1638), y(-2048), x(3072);
        CopyDir(&data_02132a4c.light[0].dir, func_02015330(x, y, z));
    }
    data_02132a4c.light[1].color = Rgb(12, 12, 17);
    {
        Fx32 z(2457), y(-2048), x(-2457);
        CopyDir(&data_02132a4c.light[1].dir, func_02015330(x, y, z));
    }
    data_02132a4c.light[2].color = Rgb(21, 21, 21);
    {
        Fx32 z(-3031), y(-2744), x(-40);
        CopyDir(&data_02132a4c.light[2].dir, func_02015330(x, y, z));
    }

    data_02132a14.diffuse        = Rgb(5, 2, 1);
    data_02132a14.ambient        = Rgb(0, 0, 0);
    data_02132a14.light[0].color = Rgb(21, 19, 18);
    {
        Fx32 z(2867), y(-2048), x(2048);
        CopyDir(&data_02132a14.light[0].dir, func_02015330(x, y, z));
    }
    data_02132a14.light[1].color = Rgb(21, 19, 18);
    {
        Fx32 z(860), y(-2048), x(-3440);
        CopyDir(&data_02132a14.light[1].dir, func_02015330(x, y, z));
    }
    data_02132a14.light[2].color = Rgb(21, 19, 18);
    {
        Fx32 z(-2949), y(-2744), x(696);
        CopyDir(&data_02132a14.light[2].dir, func_02015330(x, y, z));
    }

    data_02132b9c.diffuse        = Rgb(3, 2, 2);
    data_02132b9c.ambient        = Rgb(0, 0, 0);
    data_02132b9c.light[0].color = Rgb(31, 30, 29);
    {
        Fx32 z(2375), y(-2375), x(2375);
        CopyDir(&data_02132b9c.light[0].dir, func_02015330(x, y, z));
    }
    data_02132b9c.light[1].color = Rgb(19, 20, 20);
    {
        Fx32 z(860), y(-2048), x(-3440);
        CopyDir(&data_02132b9c.light[1].dir, func_02015330(x, y, z));
    }
    data_02132b9c.light[2].color = Rgb(23, 22, 21);
    {
        Fx32 z(-2949), y(-2744), x(286);
        CopyDir(&data_02132b9c.light[2].dir, func_02015330(x, y, z));
    }

    data_021329a4.diffuse        = Rgb(2, 3, 4);
    data_021329a4.ambient        = Rgb(0, 0, 0);
    data_021329a4.light[0].color = Rgb(24, 25, 26);
    {
        Fx32 z(-327), y(-2375), x(3317);
        CopyDir(&data_021329a4.light[0].dir, func_02015330(x, y, z));
    }
    data_021329a4.light[1].color = Rgb(23, 24, 25);
    {
        Fx32 z(3112), y(-2048), x(-1679);
        CopyDir(&data_021329a4.light[1].dir, func_02015330(x, y, z));
    }
    data_021329a4.light[2].color = Rgb(22, 21, 20);
    {
        Fx32 z(-2580), y(-2744), x(-1597);
        CopyDir(&data_021329a4.light[2].dir, func_02015330(x, y, z));
    }

    data_0213296c.diffuse        = Rgb(2, 2, 2);
    data_0213296c.ambient        = Rgb(0, 0, 0);
    data_0213296c.light[0].color = Rgb(18, 18, 18);
    {
        Fx32 z(1515), y(-2048), x(3194);
        CopyDir(&data_0213296c.light[0].dir, func_02015330(x, y, z));
    }
    data_0213296c.light[1].color = Rgb(22, 22, 22);
    {
        Fx32 z(2744), y(-2048), x(-2252);
        CopyDir(&data_0213296c.light[1].dir, func_02015330(x, y, z));
    }
    data_0213296c.light[2].color = Rgb(24, 24, 24);
    {
        Fx32 z(-2949), y(-2744), x(-778);
        CopyDir(&data_0213296c.light[2].dir, func_02015330(x, y, z));
    }

    data_02132934.diffuse        = Rgb(3, 5, 5);
    data_02132934.ambient        = Rgb(0, 0, 0);
    data_02132934.light[0].color = Rgb(20, 20, 20);
    {
        Fx32 z(-3686), y(-1638), x(1228);
        CopyDir(&data_02132934.light[0].dir, func_02015330(x, y, z));
    }
    data_02132934.light[1].color = Rgb(20, 20, 20);
    {
        Fx32 z(2457), y(-1638), x(2457);
        CopyDir(&data_02132934.light[1].dir, func_02015330(x, y, z));
    }
    data_02132934.light[2].color = Rgb(20, 20, 20);
    {
        Fx32 z(1638), y(-1638), x(-2867);
        CopyDir(&data_02132934.light[2].dir, func_02015330(x, y, z));
    }

    data_021329dc.diffuse        = Rgb(4, 5, 6);
    data_021329dc.ambient        = Rgb(0, 0, 0);
    data_021329dc.light[0].color = Rgb(22, 24, 15);
    {
        Fx32 z(1474), y(-819), x(3686);
        CopyDir(&data_021329dc.light[0].dir, func_02015330(x, y, z));
    }
    data_021329dc.light[1].color = Rgb(17, 15, 25);
    {
        Fx32 z(1843), y(1228), x(-3686);
        CopyDir(&data_021329dc.light[1].dir, func_02015330(x, y, z));
    }
    data_021329dc.light[2].color = Rgb(26, 23, 17);
    {
        Fx32 z(-3604), y(-1884), x(-573);
        CopyDir(&data_021329dc.light[2].dir, func_02015330(x, y, z));
    }

    data_021328c4.diffuse        = Rgb(3, 3, 3);
    data_021328c4.ambient        = Rgb(0, 0, 0);
    data_021328c4.light[0].color = Rgb(29, 31, 31);
    {
        Fx32 z(2252), y(-409), x(-3399);
        CopyDir(&data_021328c4.light[0].dir, func_02015330(x, y, z));
    }
    data_021328c4.light[1].color = Rgb(28, 26, 24);
    {
        Fx32 z(-3358), y(-1761), x(-1556);
        CopyDir(&data_021328c4.light[1].dir, func_02015330(x, y, z));
    }
    data_021328c4.light[2].color = Rgb(20, 20, 20);
    {
        Fx32 z(-819), y(-1925), x(3522);
        CopyDir(&data_021328c4.light[2].dir, func_02015330(x, y, z));
    }

    data_021328fc.diffuse        = Rgb(1, 1, 1);
    data_021328fc.ambient        = Rgb(0, 0, 0);
    data_021328fc.light[0].color = Rgb(16, 12, 12);
    {
        Fx32 z(2867), y(-2048), x(2048);
        CopyDir(&data_021328fc.light[0].dir, func_02015330(x, y, z));
    }
    data_021328fc.light[1].color = Rgb(12, 12, 16);
    {
        Fx32 z(2867), y(-2048), x(-2048);
        CopyDir(&data_021328fc.light[1].dir, func_02015330(x, y, z));
    }
    data_021328fc.light[2].color = Rgb(18, 18, 18);
    {
        Fx32 z(-3276), y(-2867), x(286);
        CopyDir(&data_021328fc.light[2].dir, func_02015330(x, y, z));
    }
}
}
