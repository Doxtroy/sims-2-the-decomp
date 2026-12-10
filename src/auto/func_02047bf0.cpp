/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {

typedef struct {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 h;
} Params;

struct Scene {
    virtual void f0();
    virtual void Destroy();
    virtual void Start();
    virtual void Update();
    virtual void Stop();
    Params p;
    u8 pad24[0x70 - 0x24];
    s32 x70;
};

typedef struct {
    u8 pad0[8];
    s32 x8;
    u8 padc[0xda8 - 0xc];
    Scene *obj[2];
    Params saved[2];
    Params pending[2];
    s32 frame;
    s32 pade34;
    s32 e38;
    s32 e3c;
    u8 e40;
    u8 state[2];
} Game;

extern s32 data_027e0000;
extern u32 data_027e0004;
extern void *data_02139e8c;
extern void *data_0213d95c;
extern u8 data_02139fb4[];
extern void *data_0213f98c;
extern u8 data_02139c3c[];
extern u8 data_0213e3d4[];

void func_020451e4(void *);
void func_0204fa4c(void *);
void func_020bb914(void *);
u32 func_020bc93c(void *);
void func_0204fdec(void);
void func_0205871c(Game *, s32, s32, s32, s32, u8);
s32 func_0204ed28(void);
s32 func_0204ed50(void);
void func_0204ee58(void);
void func_02044378(s32);
Scene *func_02046c24(Game *, s32, s32, s32, s32);
void func_0204eea4(void);
void func_02010820(void);
void func_0203be64(void);
void func_0203ed6c(void);
void func_0203f514(void *);
void func_020490e4(void);
void func_0205844c(Game *);
void func_02053340(void *);
void func_020bc8dc(void *);
void func_020d6048(void);

void func_02047bf0(Game *g) {
    s32 flag;
    u32 i;
    s32 kind;

    flag = 0;
    func_020451e4(data_02139e8c);
    func_0204fa4c(data_0213d95c);
    func_020bb914(data_02139fb4);
    func_020bc93c(data_0213f98c);
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        func_0204fdec();
    }
    if (g->obj[1] != 0) {
        kind = g->obj[1]->p.type;
    } else {
        kind = 0x32;
    }
    if (kind == 0xc && g->e38 >= 0 && g->pending[1].type == 0x32 && (data_027e0004 & (0x4020 << data_027e0000)) == 0 &&
        g->x8 == 0) {
        data_027e0000 = 1;
        func_0205871c(g, g->e38, g->e3c, 0, 0, 1);
        g->e3c = -1;
        g->e38 = -1;
        if (g->e40 != 0) {
            g->obj[1]->x70 = 1;
        }
        g->e40 = 0;
    }
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        if (func_0204ed28() != 0) {
            if (func_0204ed50() == 0) {
                u32 m         = 0x800020 << data_027e0000;
                u32 v         = data_027e0004 & ~m;
                data_027e0004 = v;
                if (g->pending[i].type != 0x32 && g->state[i] == 4) {
                    data_027e0004 = v | m;
                    g->state[i]   = 1;
                    if (g->obj[i] != 0) {
                        g->obj[i]->Stop();
                        g->saved[i] = g->obj[i]->p;
                        if (g->obj[i] != 0) {
                            g->obj[i]->Destroy();
                        }
                        g->obj[i] = 0;
                        func_0204fdec();
                        flag = 1;
                    }
                }
            } else {
                if (g->state[i] == 3 && g->pending[i].type == 0x32 && g->obj[i] != 0) {
                    g->obj[i]->Update();
                }
            }
        } else {
            s32 type = g->pending[i].type;
            if (type != 0x32) {
                func_0204ee58();
                data_027e0004 |= 0x20 << data_027e0000;
                g->state[i] = 4;
                if (i == 1 && g->pending[0].type != 0x32 && g->state[0] != 4) {
                    if (data_027e0000 == 0) {
                        data_027e0000 = 1;
                    } else {
                        data_027e0000 = 0;
                    }
                    func_0204ee58();
                    data_027e0004 |= 0x20 << data_027e0000;
                    if (data_027e0000 == 0) {
                        data_027e0000 = 1;
                    } else {
                        data_027e0000 = 0;
                    }
                    g->state[0] = 4;
                }
            } else if ((g->x8 <= 0 || i == 0) && (data_027e0004 & (0x4000 << data_027e0000)) == 0 && type == 0x32 &&
                       g->obj[i] != 0) {
                g->obj[i]->Update();
            }
        }
    }
    if ((data_027e0004 & 0x400) != 0x400) {
        func_02044378(flag);
    }
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        if (g->state[i] == 1) {
            g->state[i]        = 3;
            g->obj[i]          = func_02046c24(g, g->pending[i].type, g->pending[i].a, g->pending[i].b, g->pending[i].c);
            g->pending[i].type = 0x32;
            data_027e0004 |= 0x20 << data_027e0000;
            if (g->obj[i] != 0) {
                g->obj[i]->Start();
            }
            func_0204eea4();
            data_027e0004 &= ~(0x800000 << data_027e0000);
        }
    }
    for (i = 0; i < 2; i++) {
        data_027e0000 = i;
        func_02010820();
        func_0203be64();
        func_0203ed6c();
        func_0203f514(data_02139c3c + data_027e0000 * 0x34);
        func_020490e4();
    }
    if (g->x8 >= 1) {
        func_0205844c(g);
    }
    func_02053340(data_0213e3d4);
    func_020bc8dc(data_0213f98c);
    *(volatile u32 *) 0x04000540 = 3;
    func_020d6048();
    g->frame++;
}
}
