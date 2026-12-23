/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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

extern u8 data_021258a8[];
extern u8 data_021258b4[][11];

void func_0203d430(void *bs, u32 val, s32 count);
void func_0203d49c(void *bs, u8 val, s32 count);
void func_0203d50c(void *bs, u8 val);
void func_020ac034(u32 n, void *bs);
void func_020ac168(Tok *p, void *bs, State *st);

/* Writes a token list to the bit stream: header, leading run of type 10 tokens, then one code per token
 * (chosen by the kind of the previous one) followed by the run of type 10 tokens after it. */
void func_020ac60c(void *bs, Tok *p, s32 n, u32 id, Hdr *hdr) {
    State st;
    Tok *end;
    u8 mode;
    Tok *q;
    u8 code;

    end = p + n;
    if (n == 0) {
        n = 1;
    }
    st.kind = 4;
    st.f16  = hdr->fA;
    st.f17  = 0;
    st.f18  = hdr->fB;
    st.f19  = 0;
    func_0203d430(bs, n, 0x10);
    func_0203d430(bs, id, 4);
    func_0203d49c(bs, hdr->f2, 8);
    func_0203d49c(bs, (hdr->fC - 50) / 5, 5);
    func_0203d49c(bs, hdr->fA, 5);
    func_0203d49c(bs, hdr->fB, 5);
    func_0203d49c(bs, hdr->f7, 3);
    func_0203d49c(bs, hdr->f6 + 1, 2);
    func_0203d49c(bs, hdr->fD, 1);
    st.count = 0;
    while (p->type == 10 && p < end) {
        p++;
        st.count++;
    }
    while (st.count >= 31) {
        func_0203d49c(bs, 31, 5);
        st.count -= 31;
    }
    func_0203d49c(bs, st.count, 5);
    if (p == end) {
        return;
    }
    do {
        st.count = 0;
        q        = p + 1;
        while (q->type == 10 && q < end) {
            q++;
            st.count++;
        }
        st.shift = 0;
        switch (st.kind) {
            case 0:
                if (p->type == 0) {
                    func_020ac168(p, bs, &st);
                    func_0203d50c(bs, 0);
                } else {
                    code = data_021258b4[0][p->type];
                    if (code == 12 && data_021258a8[q->type] == 4) {
                        code     = 13;
                        st.shift = 1;
                    }
                    func_0203d49c(bs, code, 4);
                    func_020ac168(p, bs, &st);
                }
                break;
            case 1:
                break;
            case 2:
            case 3:
                if (data_021258a8[p->type] == st.kind) {
                    func_0203d49c(bs, p->arg, 5);
                } else {
                    func_0203d49c(bs, data_021258b4[st.kind][p->type], 5);
                    func_020ac168(p, bs, &st);
                }
                break;
            case 4:
                mode = data_021258b4[4][p->type];
                func_0203d49c(bs, mode, 3);
                if (data_021258a8[p->type] == 4) {
                    if (mode == 1) {
                        func_0203d50c(bs, p->arg);
                    } else if (mode == 2) {
                        func_0203d49c(bs, p->arg, 2);
                    } else if (mode == 3) {
                        func_0203d50c(bs, p->arg);
                    }
                } else {
                    func_020ac168(p, bs, &st);
                }
                break;
        }
        if (st.shift == 0) {
            st.kind = data_021258a8[p->type];
        }
        func_020ac034(st.count, bs);
        p = q;
    } while (q != end);
}
