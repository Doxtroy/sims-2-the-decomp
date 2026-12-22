/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FSFile {
    u8 unk_00[0x48];
} FSFile;

typedef struct Voice {
    void *data;
    u8 b4;
    u8 flags;
    u8 b6;
    u8 b7;
    u16 id;
    u8 ch;
    u8 hw : 1;
    u8 state : 6;
    u8 ext : 1;
    u32 size;
    u32 loopStart;
    u32 loopEnd;
    u32 x18;
    u8 pad[0x44 - 0x1c];
} Voice;

typedef struct SampleHdr {
    u16 id;
    u16 pad;
    u8 b4;
    u8 flags;
    u8 b6;
    u8 b7;
    u32 size;
    u32 loopStart;
    u32 loopEnd;
    u32 x18;
    u8 rest[0xc];
} SampleHdr;

typedef struct BankHdr {
    u32 x0;
    u32 x4;
    u32 tbl1;
    u32 xc;
    u32 tbl2;
    u8 rest[0x14];
} BankHdr;

typedef struct Param {
    u8 type;
    s32 a;
    s32 b;
} Param;

typedef struct Filter {
    u8 type;
    s32 a;
    s32 b;
    u8 coef[0x20];
} Filter;

typedef struct Stream {
    void *data;
    u32 pos;
    u32 size;
    u8 hist[0x20];
    u8 is16;
} Stream;

typedef struct G {
    u8 pad[0x54];
    u16 mask;
} G;

extern FSFile data_021423c4;
extern G data_02142d08;
extern u8 data_02142d3c[];
extern s32 data_021396ac;
extern s32 data_027e0004;
extern u8 data_02136a80[];

s32 func_020ff61c(FSFile *, u32, s32);
u32 func_020ff688(FSFile *, void *, u32);
u8 func_020d3a18(void);
void *func_02046580(u32, s32, s32);
void func_02046424(void *);
void func_020fcec0(void);
s32 func_02104020(void);
void func_020fcea8(void);
void func_0203e328(void);
void func_020d6eec(void *, void *, u32, u8);
void func_0204630c(void *, s32, u32);
void *func_02046254(void *, const void *, u32);
void func_020d8088(Filter *);
void func_020d79c0(Filter *, Stream *, u32);

static inline void Check(void) {
    s32 t;
    if (data_027e0004 & 0x40000000) {
        func_020fcec0();
        t = func_02104020();
        func_020fcea8();
        if (t != data_021396ac) {
            func_0203e328();
            for (;;) {
            }
        }
    }
}

static inline u8 FindFree(u16 mask) {
    s32 i;
    for (i = 15; i >= 0; i--) {
        if (mask & (1 << i)) {
            return i;
        }
    }
    return 0xff;
}

s32 func_020d68c4(s32 idx, Voice *v, s32 flag, Param p) {
    u32 off;
    SampleHdr hdr;
    BankHdr bank;
    volatile Param s;
    Filter f;
    Stream st;
    s32 ok;
    s32 m;
    u32 allocSize;
    void *buf;
    s32 alloc;
    u32 n;

    func_020ff61c(&data_021423c4, 0, 0);
    func_020ff688(&data_021423c4, &bank, 0x14);
    func_020ff61c(&data_021423c4, bank.tbl1 + idx * 4, 0);
    func_020ff688(&data_021423c4, &off, 4);
    func_020ff61c(&data_021423c4, off, 0);
    func_020ff688(&data_021423c4, &hdr, 0x24);
    v->id        = idx;
    v->state     = 0;
    v->b4        = hdr.b4;
    v->flags     = hdr.flags;
    v->b6        = hdr.b6;
    v->b7        = hdr.b7;
    v->size      = hdr.size;
    v->loopStart = hdr.loopStart;
    v->loopEnd   = hdr.loopEnd;
    v->x18       = hdr.x18;
    if (v->b7 & 0x80) {
        v->b7 &= ~0x80;
    } else {
        v->b7 = 0x20;
    }
    ok = 1;
    if (flag == 0 || data_02142d08.mask == 0) {
        ok = 0;
    } else if (v->flags & 0x10) {
        if (v->flags & 8) {
            m = 7;
        } else if (v->flags & 2) {
            m = 1;
        } else {
            m = 3;
        }
        if ((v->loopStart & m) || (v->loopEnd & m)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        v->hw = 0;
        v->ch = func_020d3a18();
        if (v->ch == 0xff) {
            return 0;
        }
    } else {
        v->hw = 1;
        v->ch = FindFree(data_02142d08.mask);
        if (v->ch == 0xff) {
            return 0;
        }
    }
    func_020ff61c(&data_021423c4, bank.tbl2 + hdr.id * 4, 0);
    func_020ff688(&data_021423c4, &off, 4);
    func_020ff61c(&data_021423c4, off, 0);
    if (v->size != 0) {
        alloc   = 0;
        v->data = NULL;
        if (v->flags & 8) {
            allocSize = (((v->size + 8) & ~7) >> 1) + 4;
            if (!v->hw || p.type != 7) {
                n = v->size + 1;
                v->flags &= ~8;
                alloc = 1;
                if (v->flags & 2) {
                    n <<= 1;
                }
                v->data = func_02046580(n, 3, 4);
                if (v->data == NULL) {
                    return 0;
                }
            }
        } else if (v->flags & 2) {
            allocSize = ((v->size + 1) * 2 + 3) & ~3;
        } else {
            allocSize = (v->size + 4) & ~3;
        }
        buf = func_02046580(allocSize, 3, 4);
        if (buf == NULL) {
            if (v->data != NULL) {
                func_02046424(v->data);
            }
            return 0;
        }
        func_020ff688(&data_021423c4, buf, allocSize);
        Check();
        if (alloc == 1) {
            func_020d6eec(v->data, buf, v->size + 1, (v->flags & 2) != 0);
            func_02046424(buf);
        } else {
            v->data = buf;
        }
        s = p;
        if (s.type != 7) {
            f.type  = s.type;
            f.a     = s.a;
            f.b     = s.b;
            st.is16 = (v->flags & 2) != 0;
            st.pos  = 0;
            st.data = v->data;
            st.size = v->size;
            func_0204630c(st.hist, 0, 0x20);
            if (f.type < 2) {
                func_02046254(f.coef, data_02136a80 + f.type * 0x20, 0x20);
            } else if (f.type < 7) {
                func_020d8088(&f);
            }
            func_020d79c0(&f, &st, v->size);
        }
    } else {
        return 0;
    }
    if (!v->hw) {
        data_02142d3c[v->ch] = 5;
    } else {
        data_02142d08.mask &= ~(1 << v->ch);
    }
    return 1;
}
