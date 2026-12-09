/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void func_020fae94(void *p, u32 size);
void func_020f9528(void);
void func_020f94b4(void *, u32, u32);
void func_020f945c(void);
void func_020f9744(void);
void func_020f95e0(void *, u32, u32);
void func_020f9570(void);
extern u32 (*data_02138a68)(u32, s32, s32);
extern s32 (*data_02138a6c)(u32);
extern u32 (*data_02138a70)(u32, s32, s32);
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

extern "C" s32 func_020be414(Tex *t, s32 now);

s32 func_020be414(Tex *t, s32 now) {
    Res *r = t->res;
    if (r != 0) {
        u32 texSize  = r->texSize;
        u32 plttSize = r->plttSize;
        s32 is4x4    = r->fmt == 5;
        if (texSize != 0) {
            t->texKey = data_02138a68(texSize, is4x4, 0);
            if (GetKeyAddr(t->texKey) == 0) {
                is4x4 = 0;
            }
            if (t->texKey == 0) {
                return 0;
            }
        }
        if (plttSize != 0) {
            t->plttKey = data_02138a70(plttSize, is4x4, 0);
            if (t->plttKey == 0) {
                if (texSize != 0) {
                    data_02138a6c(t->texKey);
                }
                return 0;
            }
        }
        if (now) {
            if (t->res->plttSize != 0) {
                func_020fae94(t->res->plttData, t->res->plttSize);
                func_020f9528();
                func_020f94b4(t->res->plttData, GetKeyAddr(t->plttKey), t->res->plttSize);
                func_020f945c();
            }
            if (t->res->texSize != 0) {
                func_020fae94(t->res->texData, t->res->texSize);
                func_020f9744();
                func_020f95e0(t->res->texData, GetKeyAddr(t->texKey), t->res->texSize);
                func_020f9570();
            }
        } else {
            t->f3();
        }
    }
    t->loaded = 1;
    return 1;
}
