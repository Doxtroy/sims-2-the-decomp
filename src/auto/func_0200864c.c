/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *type;
    void *obj;
    u8 pad[8];
    u8 sel;
    u8 pad11[3];
} Item;

typedef struct {
    u8 pad[0x2dc];
    s32 cur;
    u8 pad2e0[0x1c];
    u8 flags[8];
} O;

void func_020168a4(void *, s32);

static inline void Select(Item *it, s32 on) {
    it->sel = on;
    if (it->obj != NULL) {
        func_020168a4(it->obj, !on);
    }
}

u8 func_0200864c(O *o, Item *items, s32 apply) {
    u8 cnt[8];
    u8 found = 0;
    u8 i;
    u8 j;
    u8 k;
    u16 t;
    Item *it;

    for (i = 0; i < 8; i++) {
        cnt[i] = 0;
    }
    if (apply) {
        for (j = 0; j < 10; j++) {
            Select(&items[j], 0);
        }
    }
    for (k = 0; k < 10; k++) {
        it = &items[k];
        if (it->type == NULL) {
            continue;
        }
        t = *it->type;
        if (t == 8 || t == 0x11 || t == 0x12) {
            found = 1;
            if (apply) {
                Select(&items[k], 1);
                o->cur = k;
            }
            break;
        }
        if (t <= 8) {
            cnt[t]++;
            if (cnt[t] >= 3) {
                if (apply) {
                    Select(it, 1);
                    o->cur = k;
                }
                found = 1;
                break;
            }
        }
        if (t >= 9 && t <= 0x10) {
            if (o->flags[t - 9] != 0) {
                if (apply) {
                    Select(&items[k], 1);
                    o->cur = k;
                }
                found = 1;
                break;
            }
        }
    }
    return found;
}
