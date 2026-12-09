/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e434;
extern s32 data_02139fa4;
extern u8 *data_0213e580;

void func_02026be8(void *);
void func_020117e8(void *, s32, void *, void *);
void func_020276c8(void *);
void func_02018acc(void *);
void func_0201d124(void *);
void func_02018888(void *, s32, void *, void *);
void func_020835f0(void *, void *);
void func_02048108(s32, s32, s32, s32, s32, s32);

typedef struct {
    u8 pad[0xa];
    u16 id;
} Q;

typedef struct {
    u8 pad[4];
    Q *q;
} P;

s32 func_0202c3d8(P *p, s32 msg, u8 *obj) {
    u8 m1[0x1c];
    u8 m2[0x1c];
    u8 m3[0x3c];

    switch (msg) {
        case 10:
            func_02026be8(m1);
            *(s32 *) (m1 + 0x10) = 0;
            func_020117e8(obj, 0x26, m1, p);
            if (p->q->id == 0xa3) {
                func_020276c8(m2);
                *(u16 *) (m2 + 0x14) = 0x56;
                *(Q **) (m2 + 0x10)  = p->q;
                *(u8 **) (m2 + 0x18) = obj;
                func_020117e8(obj, 0x21, m2, 0);
                func_02018acc(m2);
            }
            func_0201d124(m3);
            *(u16 *) (m3 + 0x30) = 0x94;
            *(Q **) (m3 + 0x1c)  = p->q;
            *(s32 *) (m3 + 0x24) = 5;
            func_02018888(obj + 0xe0, 3, m3, 0);
            func_02018acc(m3);
            func_02018acc(m1);
            return 2;
        case 0x56:
            func_020835f0(data_0213e434 + 0x18, obj);
            func_02048108(data_02139fa4, 9, 0, 0, 0, 0);
            func_02048108(data_02139fa4, 10, 1, 6, *(s32 *) (data_0213e580 + 0xf4), 0);
            return 2;
    }
    return 0;
}
