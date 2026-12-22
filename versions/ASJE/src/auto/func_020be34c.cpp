/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void func_020fad58(void *p, u32 size);
void func_020f93ec(void);
void func_020f9378(void *, u32, u32);
void func_020f9320(void);
void func_020f9608(void);
void func_020f94a4(void *, u32, u32);
void func_020f9434(void);
extern u32 (*data_02138928)(u32, s32, s32);
extern s32 (*data_0213892c)(u32);
extern u32 (*data_02138930)(u32, s32, s32);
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

extern "C" s32 func_020be34c(Tex *t, s32 now);

s32 func_020be34c(Tex *t, s32 now) {
    Res *r = t->res;
    if (r != 0) {
        u32 texSize  = r->texSize;
        u32 plttSize = r->plttSize;
        s32 is4x4    = r->fmt == 5;
        if (texSize != 0) {
            t->texKey = data_02138928(texSize, is4x4, 0);
            if (GetKeyAddr(t->texKey) == 0) {
                is4x4 = 0;
            }
            if (t->texKey == 0) {
                return 0;
            }
        }
        if (plttSize != 0) {
            t->plttKey = data_02138930(plttSize, is4x4, 0);
            if (t->plttKey == 0) {
                if (texSize != 0) {
                    data_0213892c(t->texKey);
                }
                return 0;
            }
        }
        if (now) {
            if (t->res->plttSize != 0) {
                func_020fad58(t->res->plttData, t->res->plttSize);
                func_020f93ec();
                func_020f9378(t->res->plttData, GetKeyAddr(t->plttKey), t->res->plttSize);
                func_020f9320();
            }
            if (t->res->texSize != 0) {
                func_020fad58(t->res->texData, t->res->texSize);
                func_020f9608();
                func_020f94a4(t->res->texData, GetKeyAddr(t->texKey), t->res->texSize);
                func_020f9434();
            }
        } else {
            t->f3();
        }
    }
    t->loaded = 1;
    return 1;
}
