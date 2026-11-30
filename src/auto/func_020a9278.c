/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f : 2;
    u8 rest : 6;
} B1;
typedef struct {
    u8 v;
    u8 pad[0x23];
} E;
typedef struct {
    u8 pad[0x3b];
    u8 id;
    u8 pad2[6];
    E e[32];
} G;
typedef struct {
    u8 pad[0xe];
    u8 v[8][4];
} P;
extern G *data_021424d4;
extern u8 data_02142848[];
extern s32 data_02142548[];

void func_020a9278(P *p) {
    s32 i, j;
    for (i = 0; i < 8; i++) {
        if (((u8 *) p)[2] & (1 << i)) {
            for (j = 0; j < 4; j++) {
                data_021424d4->e[i * 4 + j].v = p->v[i][j];
            }
        } else {
            for (j = 0; j < 4; j++) {
                data_021424d4->e[i * 4 + j].v = 0;
            }
        }
    }
    for (i = data_02142848[0x10] - 1; i >= 0; i--) {
        if (data_021424d4->id == data_02142848[i + 0x634] && *(s32 *) ((u8 *) data_02142548 + i * 0x18) != 0) {
            B1 *q = (B1 *) ((u8 *) data_021424d4 + 0x94d + i * 0x20);
            q->f  = (u8) (q->f | 2);
        }
    }
}
