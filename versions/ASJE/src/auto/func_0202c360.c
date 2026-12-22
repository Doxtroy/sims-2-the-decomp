/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *data_0213e2f4;
extern s32 data_02139e64;
extern u8 *data_0213e440;

void func_02026b70(void *);
void func_020117e8(void *, s32, void *, void *);
void func_02027650(void *);
void func_02018acc(void *);
void func_0201d0ac(void *);
void func_02018888(void *, s32, void *, void *);
void func_02083578(void *, void *);
void func_02048090(s32, s32, s32, s32, s32, s32);

typedef struct {
    u8 pad[0xa];
    u16 id;
} Q;

typedef struct {
    u8 pad[4];
    Q *q;
} P;

s32 func_0202c360(P *p, s32 msg, u8 *obj) {
    u8 m1[0x1c];
    u8 m2[0x1c];
    u8 m3[0x3c];

    switch (msg) {
        case 10:
            func_02026b70(m1);
            *(s32 *) (m1 + 0x10) = 0;
            func_020117e8(obj, 0x26, m1, p);
            if (p->q->id == 0xa3) {
                func_02027650(m2);
                *(u16 *) (m2 + 0x14) = 0x56;
                *(Q **) (m2 + 0x10)  = p->q;
                *(u8 **) (m2 + 0x18) = obj;
                func_020117e8(obj, 0x21, m2, 0);
                func_02018acc(m2);
            }
            func_0201d0ac(m3);
            *(u16 *) (m3 + 0x30) = 0x94;
            *(Q **) (m3 + 0x1c)  = p->q;
            *(s32 *) (m3 + 0x24) = 5;
            func_02018888(obj + 0xe0, 3, m3, 0);
            func_02018acc(m3);
            func_02018acc(m1);
            return 2;
        case 0x56:
            func_02083578(data_0213e2f4 + 0x18, obj);
            func_02048090(data_02139e64, 9, 0, 0, 0, 0);
            func_02048090(data_02139e64, 10, 1, 6, *(s32 *) (data_0213e440 + 0xf4), 0);
            return 2;
    }
    return 0;
}
