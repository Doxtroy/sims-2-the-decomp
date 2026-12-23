/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStream BitStream;
typedef struct Tok {
    u8 type;
    u8 arg;
} Tok;

typedef struct Hdr {
    u8 pad0[2];
    u8 f2;
    u8 pad3[3];
    s8 f6;
    u8 f7;
    u8 pad8[2];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 fD;
} Hdr;

typedef struct State {
    u8 pad0[8];
    u32 kind;
    u32 count;
    u8 pad10[5];
    u8 shift;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
} State;

extern "C" {
extern Tok data_02134a4c;
extern u8 data_021254fc[];
extern u8 data_02125508[][4];
extern u8 data_02125510[];
s32 func_0203d414(BitStream *bs, s32 n);
u8 func_0203d46c(BitStream *bs, s32 n);
u32 func_0203d4b8(BitStream *bs);
u32 func_020abe84(BitStream *bs);
void func_020abc54(Tok **p, BitStream *bs, State *st);
void func_020abd2c(Tok **p, BitStream *bs, State *st, s32 kind);
void func_020ac168(BitStream *bs, Tok *p, s32 *count, u8 *id, Hdr *hdr);
}

static inline void Fill(Tok **p, u32 n) {
    Tok z = data_02134a4c;
    u32 i;
    for (i = 0; i < n; i++) {
        *(*p)++ = z;
    }
}

/* Reads a token list from the bit stream: header, leading run of type 10 tokens, then one code per token
 * (read by the kind of the previous one) followed by the run of type 10 tokens after it. */
void func_020ac168(BitStream *bs, Tok *toks, s32 *count, u8 *id, Hdr *hdr) {
    State st;
    Tok *p = toks;
    Tok *end;
    u32 v;

    st.kind  = 4;
    *count   = func_0203d414(bs, 16);
    end      = p + *count;
    *id      = func_0203d46c(bs, 4);
    hdr->f2  = func_0203d46c(bs, 8);
    hdr->fC  = func_0203d46c(bs, 5) * 5 + 50;
    hdr->fA  = func_0203d46c(bs, 5);
    hdr->fB  = func_0203d46c(bs, 5);
    hdr->f7  = func_0203d46c(bs, 3);
    hdr->f6  = func_0203d46c(bs, 2) - 1;
    hdr->fD  = func_0203d46c(bs, 1);
    st.f16   = hdr->fA;
    st.f17   = 0;
    st.f18   = hdr->fB;
    st.f19   = 0;
    st.count = 0;
    v        = func_0203d46c(bs, 5);
    while (v == 31) {
        st.count += 31;
        v = func_0203d46c(bs, 5);
    }
    st.count += v;
    Fill(&p, st.count);
    if (p == end) {
        return;
    }
    do {
        st.shift = 0;
        switch (st.kind) {
            case 0:
                func_020abc54(&p, bs, &st);
                break;
            case 1:
                break;
            case 2:
            case 3:
                v = func_0203d46c(bs, 5);
                if (v >= 27) {
                    func_020abd2c(&p, bs, &st, data_02125508[st.kind - 2][v - 28]);
                } else {
                    p->type = st.kind + 5;
                    p->arg  = v;
                    p++;
                }
                break;
            case 4:
                v = func_0203d46c(bs, 3);
                switch (v) {
                    case 1:
                        v       = func_0203d4b8(bs);
                        p->type = 6;
                        p->arg  = v;
                        p++;
                        break;
                    case 2:
                        v       = func_0203d46c(bs, 2);
                        p->type = 4;
                        p->arg  = v;
                        p++;
                        break;
                    case 3:
                        v       = func_0203d4b8(bs);
                        p->type = 5;
                        p->arg  = v;
                        p++;
                        break;
                    default:
                        func_020abd2c(&p, bs, &st, data_021254fc[v - 4]);
                        break;
                }
                break;
        }
        if (st.shift == 0) {
            st.kind = data_02125510[p[-1].type];
        }
        st.count = func_020abe84(bs);
        Fill(&p, st.count);
        if (p > end) {
            return;
        }
    } while (p != end);
}
