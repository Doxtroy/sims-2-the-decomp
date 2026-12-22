/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void func_020fa980(void *p, u32 size);
void func_020f9014(void);
void func_020f8fa0(void *, u32, u32);
void func_020f8f48(void);
void func_020f9230(void);
void func_020f90cc(void *, u32, u32);
void func_020f905c(void);
extern u32 (*data_02138554)(u32, s32, s32);
extern s32 (*data_02138558)(u32);
extern u32 (*data_0213855c)(u32, s32, s32);
}

struct Res {
    void *texData;
    void *plttData;
    u16 plttSize;
    u16 pad;
    u32 unkC;
    u32 texSize;
    u8 pad2[6];
    u8 fmt;
};

static inline u32 GetKeyAddr(u32 key) {
    return (key & 0xffff) << 3;
}

class Tex {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    u32 texKey;
    u32 unk8;
    u32 plttKey;
    u8 loaded;
    Res *res;
    s32 Load(s32 now);
};

extern "C" s32 func_020bdf48(Tex *t, s32 now);

s32 func_020bdf48(Tex *t, s32 now) {
    Res *r = t->res;
    if (r != 0) {
        u32 texSize  = r->texSize;
        u32 plttSize = r->plttSize;
        s32 is4x4    = r->fmt == 5;
        if (texSize != 0) {
            t->texKey = data_02138554(texSize, is4x4, 0);
            if (GetKeyAddr(t->texKey) == 0) {
                is4x4 = 0;
            }
            if (t->texKey == 0) {
                return 0;
            }
        }
        if (plttSize != 0) {
            t->plttKey = data_0213855c(plttSize, is4x4, 0);
            if (t->plttKey == 0) {
                if (texSize != 0) {
                    data_02138558(t->texKey);
                }
                return 0;
            }
        }
        if (now) {
            if (t->res->plttSize != 0) {
                func_020fa980(t->res->plttData, t->res->plttSize);
                func_020f9014();
                func_020f8fa0(t->res->plttData, GetKeyAddr(t->plttKey), t->res->plttSize);
                func_020f8f48();
            }
            if (t->res->texSize != 0) {
                func_020fa980(t->res->texData, t->res->texSize);
                func_020f9230();
                func_020f90cc(t->res->texData, GetKeyAddr(t->texKey), t->res->texSize);
                func_020f905c();
            }
        } else {
            t->f3();
        }
    }
    t->loaded = 1;
    return 1;
}
