/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 p;
    u8 pad4;
    u8 flags;
    s8 vol;
    u8 pad7;
    u16 id;
    u8 ch;
    u8 b0 : 1;
    u8 state : 6;
    u8 b7 : 1;
    u32 len;
    u32 loopStart;
    u32 loopLen;
    s32 timer;
    s32 h1c;
    u8 pad20[0x38 - 0x20];
    s32 pos[3];
} Ent;

typedef struct {
    u32 data;
    s32 pos;
    s32 f8;
    u16 vol;
    u16 fe;
    u32 f10;
    u32 f14;
} Chan;

typedef struct {
    u8 pad[0x12];
    u16 x12;
    u8 pad2[0xac - 0x14];
    Ent ent[16];
} Cfg;

typedef struct {
    s32 x0;
    u8 pad[0x14];
} Chn;

typedef struct {
    u8 type;
    s32 a;
    s32 b;
} Param;

extern Ent data_021427b4[];
extern Chan data_02142408[];
extern Cfg data_02142708;
extern Chn data_02142410[];

s32 func_020d68c4(s32 idx, Ent *v, s32 flag, Param p);
void func_020d66bc(u32 h);
void lbl_020fd2d4(s32, s32, s32, s32);
s32 func_020fd5b8(void);
void func_020d6394(u32 h);
void func_020fd5f8(s32);
void func_020fd150(s32, s32);

static inline void SetDiv64_32(s64 num, u32 den) {
    *(volatile u16 *) 0x04000280 = 2;
    *(volatile s64 *) 0x04000290 = num;
    *(volatile u64 *) 0x04000298 = den;
}

static inline s32 GetDiv32(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x040002A0;
}

static inline void Tail(u32 h) {
    Ent *e;
    s32 t;

    e = &data_021427b4[h & 0xFF];
    if (h == 0xFFFFFFFF) {
        return;
    }
    if (e->p == 0) {
        return;
    }
    if (e->state != 0) {
        return;
    }
    if (e->b0 == 1) {
        func_020fd5f8(1);
        t                            = e->timer;
        *(volatile u16 *) 0x04000280 = 0;
        *(volatile u32 *) 0x04000290 = 0xFFB0FF;
        *(volatile u64 *) 0x04000298 = (u32) t;
        while (*(volatile u16 *) 0x04000280 & 0x8000) {
        }
        func_020fd150(1 << e->ch, *(volatile s32 *) 0x040002A0);
    } else {
        SetDiv64_32((s64) e->timer << 16, data_02142708.x12);
        data_02142410[e->ch].x0 = GetDiv32();
    }
}

u32 func_020d76cc(u16 id, s32 flag, Param p, s32 *pos) {
    volatile s32 fr[3];
    Chan *c;
    u8 slot;
    u32 h;
    Ent *e;
    s32 i;
    s32 v;

    h    = 0xFFFFFFFF;
    slot = 0xff;
    for (i = 15; i >= 0; i--) {
        if (data_02142708.ent[i].p == 0) {
            slot = i;
            break;
        }
    }
    if (slot != 0xff) {
        e = &data_021427b4[slot];
        if (func_020d68c4(id, e, flag, p) == 0) {
            return 0xFFFFFFFF;
        }
        if (pos == NULL) {
            e->b7 = 0;
        } else {
            v         = pos[0];
            fr[0]     = v;
            e->pos[0] = v;
            v         = pos[1];
            fr[1]     = v;
            e->pos[1] = v;
            v         = pos[2];
            fr[2]     = v;
            e->pos[2] = v;
            e->b7     = 1;
        }
        h = slot | (id << 8);
        if (e->b0 == 1) {
            func_020d66bc(h);
            lbl_020fd2d4(1 << e->ch, 0, 0, 0);
            e->h1c = func_020fd5b8();
        } else {
            c = &data_02142408[e->ch];
            if (e->flags & 2) {
                c->data = ((u32) e->p >> 1) | 0x80000000;
            } else {
                c->data = e->p;
            }
            c->pos = 0;
            if (e->flags & 0x10) {
                c->f10 = c->data + e->loopLen;
                c->f14 = e->loopLen - e->loopStart;
            } else {
                c->f10 = c->data + e->len;
                c->f14 = 0;
            }
            func_020d6394(h);
            Tail(h);
        }
    }
    return h;
}
