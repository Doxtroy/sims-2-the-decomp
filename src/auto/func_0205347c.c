/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "m2c.h"

typedef struct W {
    s32 v;
} W;

typedef struct Node {
    s8 prev;
    s8 next;
    u8 state;
    u8 pad;
    W dist;
} Node;

typedef struct Info {
    u8 pad[0x10];
    struct Info *nb[6];
    s32 cost[6];
    u8 pad2[0x4a - 0x40];
    u8 idx;
} Info;

typedef struct Graph {
    Info *info[32];
    u8 count;
} Graph;

s8 *func_02046880(s32, s32, s32);

s8 *func_0205347c(Graph *g, s32 dst, s32 src) {
    u8 F[0x2c];
    s8 path[0x24];
    Node nodes[32];
    s32 i;
    s8 cur;
    s8 bi, prev, pb, k;
    s32 j;
    s32 t;
    s32 c;
    s32 md;
    Info *in;
    Info *e;
    Node *m;
    s32 nd;
    s32 cnt;
    s8 *buf;
    s32 q;
    s32 n2;
    s8 p;

    for (i = 0; i < g->count; i++) {
        nodes[i].prev   = -1;
        nodes[i].next   = -1;
        nodes[i].state  = 0;
        nodes[i].dist.v = 0x7ffffffe;
    }
    nodes[src].state    = 1;
    cur                 = src;
    *(s32 *) (F + 0x8)  = 0;
    *(s32 *) (F + 0x10) = *(s32 *) (F + 0x8);
    nodes[src].dist.v   = *(s32 *) (F + 0x10);
    while (cur != -1) {
        *(s32 *) (F + 0xc)  = 1;
        *(s32 *) (F + 0x14) = *(s32 *) (F + 0xc);
        *(s32 *) (F + 0)    = 0x7ffffffe + *(s32 *) (F + 0x14);
        k                   = cur;
        bi                  = -1;
        prev                = -1;
        pb                  = -1;
        for (; k != -1; k = nodes[k].next) {
            t                   = *(s32 *) (F + 0);
            *(s32 *) (F + 0x18) = t;
            if (nodes[k].dist.v < t) {
                *(W *) (F + 0x1c) = nodes[k].dist;
                *(s32 *) (F + 0)  = ((W *) (F + 0x1c))->v;
                pb                = prev;
                bi                = k;
            }
            prev = k;
        }
        if (bi == dst) {
            break;
        }
        if (pb == -1) {
            cur = nodes[cur].next;
        } else {
            nodes[pb].next = nodes[bi].next;
        }
        nodes[bi].state = 2;
        nodes[bi].next  = -1;
        for (j = 0; j < 6; j++) {
            in = g->info[bi];
            e  = in->nb[j];
            if (e != 0) {
                m                   = &nodes[e->idx];
                c                   = in->cost[j];
                *(s32 *) (F + 0x20) = c;
                nd                  = nodes[bi].dist.v;
                nd += c;
                *(s32 *) (F + 4) = nd;
                if (m->state != 2) {
                    md                  = m->dist.v;
                    *(s32 *) (F + 0x24) = md;
                    if (nd < md) {
                        *(s32 *) (F + 0x28) = nd;
                        m->dist.v           = nd;
                        m->prev             = bi;
                        if (m->state != 1) {
                            m->state = 1;
                            m->next  = cur;
                            cur      = e->idx;
                        }
                    }
                }
            }
        }
    }
    if (nodes[dst].dist.v == 0x7ffffffe) {
        return 0;
    }
    cnt = 0;
    for (p = dst; p != -1; p = nodes[p].prev) {
        path[cnt] = p;
        cnt++;
    }
    buf = func_02046880(cnt - 1, 3, 4);
    n2  = cnt - 2;
    for (q = 0; q < n2; q++) {
        buf[q] = path[n2 - q];
    }
    buf[cnt - 2] = -1;
    return buf;
}
