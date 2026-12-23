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
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) {
        x.v = a;
        y.v = b;
        z.v = c;
    }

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
};

struct Thing {
    u8 unk_00[0x78];
    Vec3 pos;
    u8 unk_84[0xdc - 0x84];
    u8 dirty;
    u8 unk_dd[3];
    u8 unk_e0[4];
};

struct Ent {
    u8 unk_00[0x18];
    u16 f18;
    u8 unk_1a[0x12];
};

struct Slot {
    u8 unk_00[0xa38];
    s32 type;
    u16 f3c;
    u16 f3e;
    u8 f40;
    u8 f41;
    u8 unk_42[6];
    u16 f48;
    u8 unk_4a[2];
};

struct Mgr {
    u8 unk_00[0xf4];
    s32 cur;
    Thing *player;
};

struct O {
    Ent e[0x39];
};

struct G {
    u32 flags;
    u8 unk_04[0x14];
    u8 unk_18[0x2f68];
    u8 b2f78;
};

struct MsgA {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 p21[3];
};

extern "C" {
void func_01ffabc8(void *, s32, s32);
void func_02011090(Thing *, s32, s32, s32, s32);
void func_020117e8(Thing *, s32, MsgA *, s32);
Thing *func_02014c28(Thing *, s32);
void func_02018ac4(MsgA *);
void func_0201dcd8(MsgA *);
Thing *func_020468a0(s32, s32, s32);
s32 func_0204cbc0(s32, s32);
s32 func_020646f8(G *, s32);
void func_0208235c(Thing *, s32, s32);
s32 func_02083be4(void *, u16);
void func_020872cc(Mgr *, Thing *);
Thing *func_020879f8(Mgr *, s32);
void func_0209afa0(s32, Vec3 *);
s32 func_0209b190(Mgr *, s32);
s32 func_0209b1f0(Mgr *, s32, u8);
extern Mgr *data_0213e0a8;
extern G *data_0213df5c;
extern s32 data_027e1124;

static inline void Anim(Thing *t) {
    MsgA m;
    func_0201dcd8(&m);
    m.f1c = 0x1e;
    m.f20 = 1;
    func_020117e8(t, 0x46, &m, 0);
    func_02011090(t, 0, 1, 1, 0);
    func_02018ac4(&m);
}

static inline void SetPos(Thing *t, const Vec3 &p) {
    if (p != t->pos) {
        t->pos   = p;
        t->dirty = 1;
    }
}

void func_0208052c(O *o, s32 id) {
    u8 k;
    u8 j;
    s32 n;
    s32 r;
    Thing *t;
    Thing *t2;
    Slot *s;

    for (k = 0; k < 10; k++) {
        s = (Slot *) ((u8 *) o + k * 0x4c);
        if (s->f41 == 0) {
            continue;
        }
        if (s->f40 != 0 && id == s->f3e) {
            t = func_020879f8(data_0213e0a8, o->e[s->f3c].f18);
            if (t != 0) {
                Anim(t);
            }
            SetPos(t, Vec3(data_027e1124, 0x199, data_027e1124));
            func_0208235c(t, 1, -1);
            if (s->type == 0x877 || s->type == 0x8b5) {
                func_01ffabc8(t->unk_e0, 5, 1);
                func_02011090(t, 0x13, 1, 1, 0);
                n = func_0209b190(data_0213e0a8, 4);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 4, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    SetPos(t, q);
                    for (j = 0; j < s->f48; j++) {
                        t2 = func_020879f8(data_0213e0a8, j + 0x20);
                        if (t2 != 0) {
                            Anim(t2);
                        }
                        func_0209afa0(r, &q);
                        SetPos(t2, q);
                        func_020872cc(data_0213e0a8, t2);
                    }
                }
            } else if (s->type == 0x87c) {
                func_01ffabc8(t->unk_e0, 5, 1);
                func_02011090(t, 0x13, 1, 1, 0);
                n = func_0209b190(data_0213e0a8, 6);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 6, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    SetPos(t, q);
                    for (j = 0; j < s->f48; j++) {
                        t2 = func_020879f8(data_0213e0a8, j + 0x18);
                        if (t2 != 0) {
                            Anim(t2);
                        }
                        if ((data_0213df5c->flags & 0x20) == 0) {
                            func_01ffabc8(t2->unk_e0, 0x2f, 1);
                            func_02011090(t2, 0x75, 1, 1, 0);
                        }
                        func_0209afa0(r, &q);
                        SetPos(t2, q);
                        func_020872cc(data_0213e0a8, t2);
                    }
                }
            } else if (s->type == 0x89c) {
                func_01ffabc8(t->unk_e0, 5, 1);
                func_02011090(t, 0x13, 1, 1, 0);
                n = func_0209b190(data_0213e0a8, 7);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 7, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    SetPos(t, q);
                }
            } else if (s->type == 0x8b8) {
                func_01ffabc8(t->unk_e0, 5, 1);
                func_02011090(t, 0xee, 1, 1, 0);
                n = func_0209b190(data_0213e0a8, 8);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 8, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    SetPos(t, q);
                }
            } else if (s->type == 0x863) {
                n = func_0209b190(data_0213e0a8, 6);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 6, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    SetPos(t, q);
                    t2 = func_020879f8(data_0213e0a8, 0x37);
                    if (t2 != 0) {
                        Anim(t2);
                    }
                    func_0209afa0(r, &q);
                    SetPos(t2, q);
                    func_020872cc(data_0213e0a8, t2);
                }
            }
            func_020872cc(data_0213e0a8, t);
        } else if (id == s->f3e) {
            if (s->type == 0x869) {
                n = func_0209b190(data_0213e0a8, 9);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 9, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    for (j = 0; j < s->f48; j++) {
                        t2 = func_020468a0(0x214, 3, 4);
                        if (t2 != 0) {
                            t2 = func_02014c28(t2, 0x105);
                        }
                        SetPos(t2, data_0213e0a8->player->pos);
                        func_0209afa0(r, &q);
                        SetPos(t2, q);
                        func_020872cc(data_0213e0a8, t2);
                    }
                }
            } else if (s->type == 0x862 || s->type == 0x851) {
                if (func_020646f8(data_0213df5c, 0x56) != 0) {
                    continue;
                }
                // volatile: the target reloads data_0213e0a8 after this test (no CSE); plain, nested, switch, goto, inline and
                // volatile-field forms all reuse r0
                if ((*(Mgr *volatile *) &data_0213e0a8)->cur == 0xd) {
                    if ((data_0213df5c->b2f78 == 0 ? 1 : 0) != 1) {
                        continue;
                    }
                }
                n = func_0209b190(data_0213e0a8, 0xc);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 0xc, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    t2    = func_020879f8(data_0213e0a8, 1);
                    if (t2 != 0) {
                        Anim(t2);
                    }
                    func_0209afa0(r, &q);
                    SetPos(t2, q);
                    func_020872cc(data_0213e0a8, t2);
                    for (j = 1; j < s->f48; j++) {
                        t2 = func_020879f8(data_0213e0a8, j + 0x20);
                        if (t2 != 0) {
                            Anim(t2);
                        }
                        func_0209afa0(r, &q);
                        SetPos(t2, q);
                        func_020872cc(data_0213e0a8, t2);
                    }
                }
            } else if (s->type == 0x90b) {
                if (func_020646f8(data_0213df5c, 0x56) != 0) {
                    if (data_0213e0a8->cur != 0xd) {
                        continue;
                    }
                    if ((data_0213df5c->b2f78 == 0 ? 1 : 0) == 1) {
                        continue;
                    }
                }
                n = func_0209b190(data_0213e0a8, 0xc);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 0xc, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    func_0209afa0(r, &q);
                    for (j = 0; j < s->f48; j++) {
                        t2 = func_020879f8(data_0213e0a8, j + s->f3c);
                        if (t2 != 0) {
                            Anim(t2);
                        }
                        func_0209afa0(r, &q);
                        SetPos(t2, q);
                        func_020872cc(data_0213e0a8, t2);
                    }
                }
            } else if (s->type == 0x867) {
                if (func_02083be4(data_0213df5c->unk_18, s->f48) != 6) {
                    continue;
                }
                n = func_0209b190(data_0213e0a8, 0xa);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 0xa, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    t2    = func_020468a0(0x214, 3, 4);
                    if (t2 != 0) {
                        t2 = func_02014c28(t2, 0xfd);
                    }
                    SetPos(t2, data_0213e0a8->player->pos);
                    func_0209afa0(r, &q);
                    SetPos(t2, q);
                    func_020872cc(data_0213e0a8, t2);
                }
            } else if (s->type == 0x870 || s->type == 0x871) {
                if (func_02083be4(data_0213df5c->unk_18, s->f48) != 6) {
                    continue;
                }
                n = func_0209b190(data_0213e0a8, 0xa);
                if (n > 0) {
                    Vec3 q;
                    r     = func_0209b1f0(data_0213e0a8, 0xa, func_0204cbc0(0, n - 1));
                    q.x.v = 0;
                    q.y.v = 0;
                    q.z.v = 0;
                    t2    = func_020468a0(0x214, 3, 4);
                    if (t2 != 0) {
                        t2 = func_02014c28(t2, s->f48);
                    }
                    SetPos(t2, data_0213e0a8->player->pos);
                    func_0209afa0(r, &q);
                    SetPos(t2, q);
                    func_020872cc(data_0213e0a8, t2);
                }
            }
        }
    }
}
}
