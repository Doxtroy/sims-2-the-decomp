/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020DE448Ent Func020DE448Ent;
struct Func020DE448Ent {
    s32 (*fn0)(Func020DE448Ent *);
    s32 (*fn4)(Func020DE448Ent *, u8 **, u32 *);
    void (*fn8)(Func020DE448Ent *, u32);
    u8 unk_0C[0x2C - 0x0C];
    u8 *start;
    u8 *end;
    u8 unk_34[4];
    u8 *wp;
    u8 unk_3C[4];
    u32 remain;
    s32 flag;
    s32 x48;
    u8 unk_4C[0x54 - 0x4C];
    u32 thresh;
    s32 mask;
    u8 unk_5C[0x17C - 0x5C];
};

typedef struct Func020DE448Obj {
    u8 unk_00[0xC];
    s32 cur;
    u8 unk_10[0x2E8 - 0x10];
    u32 count;
    u8 unk_2EC[4];
    Func020DE448Ent *ents;
} Func020DE448Obj;

u8 *func_020de774(u8 *, u8 *, u32);
void *func_0210816c(void *, const void *, u32);

void func_020de448(Func020DE448Obj *arg0) {
    u32 i;
    u32 avail;
    u8 *buf;
    u32 len;
    Func020DE448Ent *e;

    if (*(void **) ((u8 *) arg0->ents + (arg0->count - 1) * sizeof(Func020DE448Ent)) == 0) {
        return;
    }
    for (i = 0; i < arg0->count; i++) {
        while (arg0->ents[i].fn0(&arg0->ents[i]) != 0 &&
               (arg0->ents[i].remain > arg0->ents[i].thresh || (arg0->cur > arg0->ents[i].x48 && arg0->ents[i].remain != 0))) {
            if (arg0->ents[i].fn4(&arg0->ents[i], &buf, &len) == 0) {
                break;
            }
            if (arg0->ents[i].flag != 0) {
                len <<= 1;
            }
            if (len > arg0->ents[i].remain) {
                len = arg0->ents[i].remain;
            }
            if (arg0->cur <= arg0->ents[i].x48) {
                len &= arg0->ents[i].mask << arg0->ents[i].flag;
            }
            arg0->ents[i].remain -= len;
            avail = arg0->ents[i].end - arg0->ents[i].wp;
            if (avail < len) {
                if (avail != 0) {
                    if (arg0->ents[i].flag != 0) {
                        buf = func_020de774(buf, arg0->ents[i].wp, avail);
                    } else {
                        func_0210816c(buf, arg0->ents[i].wp, avail);
                        buf += avail;
                    }
                }
                if (arg0->ents[i].flag != 0) {
                    func_020de774(buf, arg0->ents[i].start, len - avail);
                } else {
                    func_0210816c(buf, arg0->ents[i].start, len - avail);
                }
                arg0->ents[i].wp = arg0->ents[i].start + (len - avail);
            } else {
                if (arg0->ents[i].flag != 0) {
                    func_020de774(buf, arg0->ents[i].wp, len);
                } else {
                    func_0210816c(buf, arg0->ents[i].wp, len);
                }
                arg0->ents[i].wp += len;
            }
            if (arg0->ents[i].flag != 0) {
                len >>= 1;
            }
            e = &arg0->ents[i];
            e->fn8(e, len);
        }
    }
}
