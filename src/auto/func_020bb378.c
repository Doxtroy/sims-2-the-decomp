/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void func_020fcbb0(u8 *a, u8 *b);

typedef struct Func020bb378Fx {
    s32 v;
} Func020bb378Fx;

typedef struct Func020bb378Obj {
    Func020bb378Fx unk_00[9];
    Func020bb378Fx unk_24[3];
    u8 unk_30[5][0x40];
    Func020bb378Fx unk_170[4];
    s32 unk_180[5];
    Func020bb378Fx unk_194[2];
    Func020bb378Fx unk_19C[4];
    u8 unk_1AC;
} Func020bb378Obj;

static inline void Func020bb378Set(Func020bb378Fx *d, Func020bb378Fx s) {
    d->v = s.v;
}

static inline void Func020bb378Copy00(Func020bb378Fx *d, const Func020bb378Fx *s) {
    Func020bb378Set(&d[0], s[0]);
    Func020bb378Set(&d[1], s[1]);
    Func020bb378Set(&d[2], s[2]);
    Func020bb378Set(&d[3], s[3]);
    Func020bb378Set(&d[4], s[4]);
    Func020bb378Set(&d[5], s[5]);
    Func020bb378Set(&d[6], s[6]);
    Func020bb378Set(&d[7], s[7]);
    Func020bb378Set(&d[8], s[8]);
}

static inline void Func020bb378Copy194(Func020bb378Fx *d, const Func020bb378Fx *s) {
    Func020bb378Set(&d[0], s[0]);
    Func020bb378Set(&d[1], s[1]);
}

static inline void Func020bb378Copy24(Func020bb378Fx *d, const Func020bb378Fx *s) {
    Func020bb378Set(&d[0], s[0]);
    Func020bb378Set(&d[1], s[1]);
    Func020bb378Set(&d[2], s[2]);
}

static inline void Func020bb378Copy24L2(Func020bb378Fx *d, const Func020bb378Fx *s) {
    Func020bb378Copy24(d, s);
}

u8 *func_020bb378(u8 *arg0, u8 *arg1) {
    Func020bb378Obj *d = (Func020bb378Obj *) arg0;
    Func020bb378Obj *s = (Func020bb378Obj *) arg1;

    Func020bb378Copy00(d->unk_00, s->unk_00);
    Func020bb378Copy24L2(d->unk_24, s->unk_24);
    func_020fcbb0(s->unk_30[0], d->unk_30[0]);
    func_020fcbb0(s->unk_30[1], d->unk_30[1]);
    func_020fcbb0(s->unk_30[2], d->unk_30[2]);
    func_020fcbb0(s->unk_30[3], d->unk_30[3]);
    func_020fcbb0(s->unk_30[4], d->unk_30[4]);
    Func020bb378Set(&d->unk_170[0], s->unk_170[0]);
    Func020bb378Set(&d->unk_170[1], s->unk_170[1]);
    Func020bb378Set(&d->unk_170[2], s->unk_170[2]);
    Func020bb378Set(&d->unk_170[3], s->unk_170[3]);
    d->unk_180[0] = s->unk_180[0];
    d->unk_180[1] = s->unk_180[1];
    d->unk_180[2] = s->unk_180[2];
    d->unk_180[3] = s->unk_180[3];
    d->unk_180[4] = s->unk_180[4];
    Func020bb378Copy194(d->unk_194, s->unk_194);
    Func020bb378Set(&d->unk_19C[0], s->unk_19C[0]);
    Func020bb378Set(&d->unk_19C[1], s->unk_19C[1]);
    Func020bb378Set(&d->unk_19C[2], s->unk_19C[2]);
    Func020bb378Set(&d->unk_19C[3], s->unk_19C[3]);
    d->unk_1AC = s->unk_1AC;
    return arg0;
}
