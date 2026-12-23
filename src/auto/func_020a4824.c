/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x, y;
} Pos;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3[3];
    s8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE[32];
} Info;

typedef struct {
    u8 pad0[8];
    s32 mode;
    void *saved;
    u8 pad10[0x18];
    u8 thread[0x94];
    u8 stack[0x800];
    u8 pad8BC[4];
    void *unk8C0;
    u8 pad8C4[0x1C];
    Info info;
    u8 pad90E[0x2E];
    void *unk93C;
    u8 pad940[6];
    Pos pos;
    u8 pad94A[2];
    void *unk94C;
    u8 pad950[4];
    void *unk954;
    u8 pad958[0x54];
    u8 unk9AC[0x88];
    void *bufs[2];
    u32 unkA3C;
    u8 padA40[0xC];
    u16 unkA4C;
    u16 unkA4E;
    u8 padA50[2];
    u8 flags;
    u8 padA53[8];
    u8 unkA5B;
    u8 unkA5C;
    u8 unkA5D;
    u8 unkA5E;
    u8 unkA5F;
    u8 unkA60[3];
    u8 list[8];
    u8 count;
    u8 unkA6C;
} Obj;

typedef struct {
    u8 pad0[0xB];
    u8 unkB;
} G4f8;

typedef struct {
    u8 pad0[0x664];
    u8 unk664;
    u8 unk665;
} G848;

extern u8 *data_0213e434;
extern G848 data_02142848;
extern const Pos data_0212558c[];
extern G4f8 data_021424f8;
extern u8 *data_0213d95c;

void func_020d508c(void);
void func_020d5e34(s32);
void func_020d5d44(s32);
void func_020a4c58(Obj *);
void func_02046384(void *, s32, s32);
void *func_02046880(s32, s32, s32);
void *func_0204688c(s32, s32, s32);
void *func_0203d6ac(void *);
void func_0203d5f8(void *, s32, s32);
void func_020a8898(void *, s32);
void func_021023e8(s32);
void func_021023d0(s32);
void func_020d4d08(void *);
void func_020a8d98(Obj *);
void func_020fa3d8(void *, void *, void *, void *, s32, s32);
void func_020fa26c(void *);
void func_020a746c(Obj *);
void func_020d8a70(void);
void func_020a44d0(s32, s32, s32);
void func_020a8698(void *);

static inline void SetPos(Pos *d, const Pos *s) {
    d->x = s->x;
    d->y = s->y;
}

void func_020a4824(Obj *o) {
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    void *p;
    void *q;

    o->unkA5F = *(s32 *) (data_0213e434 + 0x4804);
    o->unkA5D = data_02142848.unk665;
    o->unkA5E = data_02142848.unk664;
    func_020d508c();
    func_020d5e34(0x20);
    func_020d5d44(0x7F);
    o->count = 0;
    for (i = 0; i < 8; i++) {
        if (((u32 *) data_0213e434)[(i + 9) >> 5] & (1 << ((i + 9) & 0x1F))) {
            o->list[o->count++] = i;
        }
    }
    switch (o->mode) {
        case 2:
            o->unk8C0 = o->saved;
            func_020a4c58(o);
            break;
        case 0:
            o->unkA5C = o->list[0];
            SetPos(&o->pos, &data_0212558c[o->unkA5C]);
            func_02046384(&o->info, 0, sizeof(o->info));
            o->info.unk7 = 1;
            o->info.unk6 = 0;
            o->info.unk2 = 0xFF;
            o->info.unkC = 0x7D;
            o->info.unkA = 0xD;
            o->info.unkB = 0;
            o->info.unkD = 0;
            o->unk94C    = func_02046880(0x4000, 3, 4);
            o->unkA4C    = 0;
            o->unk954    = func_02046880(0x8000, 3, 4);
            o->unkA4E    = 0;
            p            = func_0204688c(0xC, 3, 4);
            if (p != NULL) {
                p = func_0203d6ac(p);
            }
            o->unk93C = p;
            func_0203d5f8(o->unk93C, 0x3E00, 3);
            for (j = 0; j < 2; j++) {
                o->bufs[j] = func_02046880(0x14020, 3, 4);
            }
            o->unkA3C = ((u32) o->bufs[1] + 0x1F) & ~0x1F;
            func_020a8898(o->unk9AC, 1);
            break;
        case 1:
            o->unkA5C = 8;
            SetPos(&o->pos, &data_0212558c[o->unkA5C]);
            func_02046384(&o->info, 0, sizeof(o->info));
            o->info.unk7 = 1;
            o->info.unk6 = 0;
            o->info.unkC = 0x7D;
            o->info.unkA = 0xD;
            o->info.unkB = 0;
            o->unk94C    = NULL;
            o->unkA4C    = 0;
            o->unk954    = func_02046880(0x8000, 3, 4);
            o->unkA4E    = 0;
            q            = func_0204688c(0xC, 3, 4);
            if (q != NULL) {
                q = func_0203d6ac(q);
            }
            o->unk93C = q;
            func_0203d5f8(o->unk93C, 0x3E00, 3);
            for (k = 0; k < 2; k++) {
                o->bufs[k] = NULL;
            }
            o->unkA3C = 0;
            break;
    }
    for (l = 0; l < 3; l++) {
        o->info.unk3[l] = 0xD;
        o->unkA60[l]    = 0xD;
    }
    func_021023e8(1);
    func_021023d0(1);
    data_021424f8.unkB |= 8;
    *data_0213d95c |= 0x40;
    func_020d4d08(func_020a44d0);
    func_020a8d98(o);
    func_020fa3d8(o->thread, func_020a8698, o, o->stack + sizeof(o->stack), sizeof(o->stack), 8);
    func_020fa26c(o->thread);
    o->info.unkC = o->unkA5B;
    func_020a746c(o);
    if (o->flags & 0x20) {
        return;
    }
    if (o->unkA6C & 1) {
        o->flags &= ~8;
        o->flags |= 0x20;
        while ((o->flags & 8) == 0) {
            func_020d8a70();
        }
        o->flags &= ~0x20;
        o->unkA6C &= ~1;
    }
    o->flags &= ~1;
}
