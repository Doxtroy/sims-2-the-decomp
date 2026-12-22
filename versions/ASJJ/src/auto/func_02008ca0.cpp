/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x50];
    Vec2 pos;
};

struct Item {
    u16 *type;
    Obj *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct Src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(u16 *t);
};

struct O {
    u8 pad[0x2f2];
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
};

extern "C" {
u16 **func_02045630(Src *);
u16 **func_02045628(Src *);
void *func_020468a0(s32, s32, s32);
Obj *func_020170bc(void *, s32);
void func_02049b14(Obj *, s32);
void func_02016700(Obj *, void *);
void func_0201689c(void *, s32);
extern u8 data_021172b0[];
extern u8 data_0212f460[];

u8 func_02008ca0(O *o, Src *src, Item *items, s32 mode, u8 flag) {
    u8 found = 0;
    u8 i;
    u16 *t;
    void *p;

    for (i = 0; i < 10; i++) {
        if (items[i].type == NULL) {
            if (func_02045630(src) == NULL) {
                break;
            }
            if (flag) {
                t = *func_02045630(src);
            } else {
                t = *func_02045628(src);
            }
            if (t == NULL) {
                break;
            }
            items[i].type = t;
            src->f3(t);
            if (mode) {
                p = func_020468a0(0x74, 0, 4);
                if (p != NULL) {
                    p = func_020170bc(p, 0);
                }
                items[i].obj = (Obj *) p;
                if (*items[i].type >= 9 && *items[i].type <= 0x10) {
                    func_02049b14(items[i].obj, 2);
                } else {
                    func_02049b14(items[i].obj, 1);
                }
                func_02016700(items[i].obj, data_021172b0 + *items[i].type * 8);
                func_0201689c(items[i].obj, 1);
                items[i].obj->pos.x = items[i].pos.x;
                items[i].obj->pos.y = items[i].pos.y;
            } else if (o->f2f4 == 0 && o->f2f2 != 1) {
                p = func_020468a0(0x74, 0, 4);
                if (p != NULL) {
                    p = func_020170bc(p, 0);
                }
                items[i].obj = (Obj *) p;
                func_02049b14(items[i].obj, 1);
                func_02016700(items[i].obj, data_0212f460);
                func_0201689c(items[i].obj, 1);
                items[i].obj->pos.x = items[i].pos.x;
                items[i].obj->pos.y = items[i].pos.y;
            }
            found = 1;
            break;
        }
    }
    return found;
}
}
