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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Rot : Vec3 {
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Value {
    u8 pad0[4];
    Vec3 pos;
    u8 pad10[3];
    s8 type;
    u8 pad14[0x10];
    Rot rot;
};

struct ValueManager {
    u8 pad0[5];
    u8 count;
};

struct Node3D {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    u8 pad4[0xe - 4];
    u16 fe;
    u8 pad10[0x1c - 0x10];
    Node3D *kids[2];
    ValueManager vm;
    u8 pad2a[0x78 - 0x2a];
    Vec3 pos;
    Rot rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    const Vec3 &GetPos() const {
        return pos;
    }
    const Rot &GetRot() const {
        return rot;
    }
};

struct ListNode {
    Node3D *obj;
    ListNode *next;
};

struct Scene {
    u8 pad[4];
    s32 mode;
};

struct Game {
    u8 pad[0xda8];
    Scene *scene;
};

extern "C" {
extern s32 data_027e0000;
extern Game *data_02139e64;
ListNode *func_020455a4(void *);
Value *func_0200b828(ValueManager *, s32, s32);
Value *_ZN12ValueManager7GetByIdEl(ValueManager *, s32);
}

static inline s32 GetMode(void) {
    Game *g = data_02139e64;
    return g->scene ? g->scene->mode : 0x32;
}

extern "C" void func_02010058(void *arg) {
    Node3D *o;
    ListNode *n;
    s32 i;
    if (data_027e0000 != 0) {
        return;
    }
    if (GetMode() != 2) {
        return;
    }
    /* o also holds the list head: its second use is a split lifetime, colored after the loop constants */
    o = (Node3D *) func_020455a4(arg);
    for (n = (ListNode *) o; n != 0; n = n->next) {
        o = n->obj;
        if (o->fe > 1 && o->kids != 0) {
            for (i = 0; i < 2; i++) {
                if (o->kids[i] != 0) {
                    o->v5();
                    Value *v = func_0200b828(&o->vm, 2, i);
                    if (v == 0 && o->vm.count != 0) {
                        v = _ZN12ValueManager7GetByIdEl(&o->vm, 0);
                    }
                    if (v != 0) {
                        o->kids[i]->SetPos(v->pos);
                        if (v->type == 4) {
                            o->kids[i]->SetRot(v->rot);
                        }
                    } else {
                        o->kids[i]->SetPos(o->GetPos());
                        o->kids[i]->SetRot(o->GetRot());
                    }
                }
            }
        }
    }
}
