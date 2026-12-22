/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 op;
    u8 arg;
} Cmd;

typedef struct {
    s32 a, b, c;
} S12;

typedef struct {
    u16 cnt;
    u8 b2;
    u8 b3[2];
    u8 b5;
    s8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
} Snd;

typedef struct {
    u8 p0[0x14];
    u8 *p14;
    u8 p18[0x23];
    u8 b3b;
} G;

extern G *data_021424d4;

void func_020a9278(Snd *);
void func_020ab950(u8 **, u8 *, u8 *, u8 *, u8 *, u8 *, u8 *);
void func_020d41e4(s32, u32);
void func_020d5f80(S12 *);
void func_020d5cb8(S12);
void func_020d5f2c(S12 *, s32, s32, s32, s32);

void func_020a999c(Cmd *cmds, Snd *s, u8 **tbl, s32 flag) {
    S12 r2;
    S12 r;
    u8 *p;
    u8 a, b, c, d, e, f;
    Cmd *q;
    Cmd *q5;
    Cmd *order;
    Cmd *q4;
    Cmd *speed;
    Cmd *rate;
    Cmd *depth;
    s32 n;
    s32 type;
    s32 val;

    for (q = cmds; q->op != 10; q++) {
        if (q->op == 0) {
            s->b2 ^= 1 << q->arg;
        }
    }
    func_020a9278(s);

    order = 0;
    for (q5 = cmds; q5->op != 10; q5++) {
        if (q5->op == 5) {
            order = q5;
        }
    }
    if (order != 0) {
        s->bd = order->arg;
        if (flag != 0) {
            p      = tbl[s->bd * 2 + 1] + 1;
            n      = s->cnt & 0xf;
            s->cnt = 0x10;
            if (n != 0) {
                while (s->cnt > n) {
                    if (s->cnt != 0x10) {
                        func_020ab950(&p, &a, &b, &c, &d, &e, &f);
                    }
                    while (*p != 0) {
                        func_020ab950(&p, &a, &b, &c, &d, &e, &f);
                    }
                    p++;
                    s->cnt--;
                }
                func_020ab950(&p, &a, &b, &c, &d, &e, &f);
                data_021424d4->p14 = p;
            } else {
                data_021424d4->p14 = p;
            }
        }
    }

    speed = 0;
    for (q4 = cmds; q4->op != 10; q4++) {
        if (q4->op == 4) {
            speed = q4;
        }
    }
    if (speed != 0) {
        s->b7 = speed->arg == 3 ? 5 : speed->arg + 1;
    }

    for (q = cmds; q->op != 10; q++) {
        if (q->op == 6) {
            if (q->arg == 0) {
                if (s->bc < 200) {
                    s->bc += 5;
                }
            } else {
                if (s->bc > 50) {
                    s->bc -= 5;
                }
            }
            func_020d41e4(data_021424d4->b3b, s->bc);
        }
    }
    func_020a9278(s);

    rate  = 0;
    depth = 0;
    for (q = cmds; q->op != 10; q++) {
        if (q->op == 7) {
            rate = q;
        } else if (q->op == 8) {
            depth = q;
        }
    }
    if (rate == 0 && depth == 0) {
        return;
    }
    if (rate != 0) {
        s->ba = rate->arg;
    }
    if (depth != 0) {
        s->bb = depth->arg;
    }
    if (s->ba < 13) {
        val  = s->ba * s->ba * 0x2c + 0x200;
        type = 3;
    } else if (s->ba > 13) {
        val  = (s->ba - 12) * 100;
        type = 4;
    } else {
        func_020d5f80(&r2);
        func_020d5cb8(r2);
        return;
    }
    func_020d5f2c(&r, type, 0x8000, val, s->bb + 1);
    func_020d5cb8(r);
}
