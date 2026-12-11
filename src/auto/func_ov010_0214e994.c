/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 items[0x28];
} Row;

typedef struct {
    u8 pad0[0x9e];
    u8 sel;
} Ui;

typedef struct {
    u8 pad0[0x154];
    Row rows[1];
} Obj;

s32 func_ov010_0214e7c4(Obj *);
s32 func_ov010_0214e6ec(Obj *);
s32 func_ov010_0214e8a0(Obj *, s32);

static inline s32 Full(Obj *o) {
    s32 r = 0;
    s32 n = 0;
    s32 j;
    for (j = 0; j < 6; j++) {
        if (((u8 *) o)[j * 0x2c + 0x56] != 0) {
            n++;
        }
    }
    if (n >= 3) {
        r = 1;
    }
    return r;
}

void func_ov010_0214e994(Obj *o, s32 *out, s32 *idx) {
    u8 ok[5];
    s32 cur;
    s32 i;

    cur = ((u8 *) o)[0x1e6];
    for (i = 0; i < 5; i++) {
        *out = o->rows[cur].items[i];
        if (*out >= 0x30 && *out <= 0x31) {
            if (func_ov010_0214e7c4(o) != 0) {
                break;
            }
            ok[i] = 0;
        } else if (*out >= 0x32 && *out <= 0x33) {
            if (func_ov010_0214e6ec(o) != 0) {
                break;
            }
            ok[i] = 0;
        } else if (*out >= 0x34 && *out <= 0x35) {
            if (Full(o) != 0) {
                break;
            }
            ok[i] = 0;
        } else if (*out != 0xff) {
            if (func_ov010_0214e8a0(o, *out) != 0) {
                break;
            }
            ok[i] = 1;
        } else {
            ok[i] = 0;
        }
    }
    if (i < 5) {
        *idx = i;
        return;
    }
    for (i = 0; i < 5; i++) {
        if (ok[i] == 1) {
            *out = o->rows[cur].items[i];
            break;
        }
    }
    if (i < 5) {
        *idx = i;
        return;
    }
    for (i = 0; i < 5; i++) {
        *out = o->rows[cur].items[i];
        if (*out != 0xff) {
            *idx                               = i;
            (*(Ui **) ((u8 *) o + 0x1b4))->sel = i;
            return;
        }
    }
}
