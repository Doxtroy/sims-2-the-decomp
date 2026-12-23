/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 x;
    s16 y;
} Pt;

typedef struct {
    u8 op;
    u8 arg;
} Cmd;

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
    u8 pe[0x20];
} Snd;

typedef struct {
    u16 held;
    u16 prev;
    u16 press;
    u16 release;
    Pt pt;
    u8 touch;
    u8 pad;
} Keys;

typedef struct {
    u8 b0;
    u8 b1;
    u8 bits;
    u8 b3;
    u8 b4;
    u8 b5;
} Drum;

typedef struct {
    u8 p0[8];
    s32 kind;
    u8 pc[0x8bc - 0xc];
    s32 tick;
    s32 p8c0;
    Keys irq;
    Keys main;
    Snd cur;
    Snd saved;
    u32 *bits;
    Drum drum;
    u8 p946[0x94c - 0x946];
    Cmd *text;
    Cmd *textCur;
    Cmd *draw;
    Cmd *drawCur;
    Cmd cmds[0x20];
    void *trk;
    u8 p9a0[8];
    u8 **tbl;
    u8 p9ac[0xa40 - 0x9ac];
    u32 fa40;
    u32 fa44;
    u32 fa48;
    u16 textLen;
    u16 drawLen;
    u8 pa50[2];
    u8 flags;
    u8 ncmds;
    u8 fa54;
    u8 mode;
    u8 key;
    u8 pa57[0xa6c - 0xa57];
    u8 flags2;
} Obj;

extern s32 data_0213d95c;
extern u8 data_0212564c[];

s32 func_0204f700(s32, Pt, void *, s32, u32 *);
void func_020a9184(Cmd **, u32 *, Drum *);

static inline void Toggle(Obj *o, Cmd **cur, u32 *n) {
    if (o->flags & 4) {
        o->flags &= ~4;
        func_020a9184(cur, n, &o->drum);
    } else {
        o->flags |= 4;
        o->drum.b0   = 13;
        o->drum.b1   = 0;
        o->drum.bits = 0;
        o->drum.b3   = 4;
        o->drum.b4   = 2;
    }
}

static inline void Put(Cmd *d, Cmd *s) {
    d->op  = s->op;
    d->arg = s->arg;
}

void func_020aa030(Obj *o, s32 tick) {
    u32 sel;
    Cmd *cur;
    u32 n;
    Cmd buf[32];
    s32 v;
    s32 t;
    s32 done;
    u32 i;
    u32 j;
    Cmd *vol;
    Cmd *c;
    s32 k;
    s32 m;
    u32 s;

    n   = 0;
    cur = buf;
    if (func_0204f700(data_0213d95c, o->irq.pt, data_0212564c, 0x27, &sel) == 0) {
        sel = 0x27;
    }
    if (((o->irq.press & 0x21) && !(o->flags & 4)) || ((o->irq.release & 0x21) && (o->flags & 4))) {
        Toggle(o, &cur, &n);
    }
    if (o->irq.touch & 1) {
        if (sel == 8 || sel == 9) {
            v = o->irq.pt.y - 41;
            v = 27 - v * 28 / 56;
            if (v < 0) {
                v = 0;
            } else if (v >= 26) {
                v = 26;
            }
            if (sel == 8) {
                t = v - 13;
                if (t < 0) {
                    t = -t;
                }
                if (t <= 1) {
                    v = 13;
                }
            }
            cur->arg = v;
            if (sel == 8) {
                cur->op = 7;
                n++;
                cur++;
            } else {
                cur->op = 8;
                n++;
                cur++;
            }
        } else if (sel != o->key) {
            done = 0;
            if (sel < 7) {
                done = 1;
            } else if (sel == 7) {
                Toggle(o, &cur, &n);
                done = 1;
            } else if (sel < 12) {
                cur->op  = 6;
                cur->arg = sel - 10;
            } else if (sel < 20) {
                cur->op  = 0;
                cur->arg = sel - 12;
            } else if (sel < 22) {
                cur->op  = 5;
                cur->arg = sel - 20;
            } else if (sel < 26) {
                cur->op  = 4;
                cur->arg = sel - 22;
            } else {
                done = 1;
            }
            if (done == 0) {
                n++;
                cur++;
            }
        }
    }
    if (o->flags & 4) {
        for (i = 0; i < n; i++) {
            if (buf[i].op == 0) {
                o->drum.bits ^= 1 << buf[i].arg;
                buf[i].op  = 12;
                buf[i].arg = 0;
            }
        }
    }
    for (j = 0; j < n; j++) {
        if (buf[j].op != 12) {
            Put(&o->cmds[o->ncmds++], &buf[j]);
        }
    }
    if (tick != 0) {
        o->cmds[o->ncmds].op  = 10;
        o->cmds[o->ncmds].arg = 0;
        o->ncmds++;
        if (o->mode == 2) {
            Cmd *last[2] = {0, 0};
            vol          = 0;
            k            = 0;
            if (k < o->ncmds) {
                c = o->cmds;
                do {
                    switch (o->cmds[k].op) {
                        case 7:
                            if (o->cur.ba != o->cmds[k].arg) {
                                last[0] = c;
                            }
                            break;
                        case 8:
                            if (o->cur.bb != o->cmds[k].arg) {
                                last[1] = c;
                            }
                            break;
                        case 5:
                            vol = c;
                            break;
                        default:
                            Put(&o->text[o->textLen++], &o->cmds[k]);
                            break;
                    }
                    k++;
                    c++;
                } while (k < o->ncmds);
            }
            if (vol != 0) {
                Put(&o->text[o->textLen++], vol);
            }
            for (m = 0; m < 2; m++) {
                if (last[m] != 0) {
                    Put(&o->text[o->textLen++], last[m]);
                }
            }
            o->textCur = o->text + o->textLen;
        }
        cur      = o->cmds;
        o->ncmds = 0;
    }
    if (o->irq.touch & 1) {
        s = sel;
        if (s != 0x27 && s >= 7 && s != 8 && s != 9 && s < 26) {
            o->fa40 |= 1 << s;
            o->fa48 &= ~(1 << s);
        }
    }
}
