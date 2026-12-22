/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 type;
    u8 arg;
} Cmd;

void func_0203d4dc(void *obj, s32 n, s32 k);
void func_0203d548(void *obj, s32 a, s32 b);
void func_0203d5b8(void *obj, s32 a);
void func_020abf4c(s32 n, void *obj);

void func_020abab4(void *obj, Cmd *p, s32 n) {
    Cmd *end;
    Cmd *q;
    u32 count;
    s32 nl;

    end = p + n;
    if (n == 0) {
        n = 1;
    }
    func_0203d4dc(obj, n, 0x10);
    count = 0;
    while (p->type == 10 && p < end) {
        p++;
        count++;
    }
    while (count >= 31) {
        func_0203d548(obj, 31, 5);
        count -= 31;
    }
    func_0203d548(obj, (u8) count, 5);
    if (p == end) {
        return;
    }
    do {
        nl = 0;
        q  = p + 1;
        while (q->type == 10 && q < end) {
            q++;
            nl++;
        }
        switch (p->type) {
            case 1:
                func_0203d548(obj, p->arg, 4);
                break;
            case 2:
                func_0203d548(obj, 14, 4);
                func_0203d5b8(obj, 0);
                break;
            case 3:
                func_0203d548(obj, 14, 4);
                func_0203d5b8(obj, 1);
                break;
            case 9:
                func_0203d548(obj, 15, 4);
                break;
        }
        func_020abf4c(nl, obj);
        p = q;
    } while (q != end);
}
