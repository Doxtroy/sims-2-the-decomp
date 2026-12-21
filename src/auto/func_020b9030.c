/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void func_020b8e94(void *, u16, void *, s32);
extern void func_020ee640(void *, s32);

typedef struct Func020b9030Entry {
    /* 0x0 */ u16 unk_00;
    /* 0x2 */ u16 unk_02;
    /* 0x4 */ u16 unk_04;
} Func020b9030Entry; /* size 0x6 */

/* File header: unk_0E is the byte offset of the first block. */
typedef struct Func020b9030File {
    /* 0x0 */ u8 unk_00[0xE];
    /* 0xE */ u16 unk_0E;
} Func020b9030File;

/* Block: unk_0C is a byte offset from the start of the file. */
typedef struct Func020b9030Block {
    /* 0x0 */ u8 unk_00[0xC];
    /* 0xC */ s32 unk_0C;
} Func020b9030Block;

typedef struct Func020b9030Obj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ u8 unk_04[0x58];
    /* 0x5C */ Func020b9030File *unk_5C;
    /* 0x60 */ u8 unk_60[8];
    /* 0x68 */ Func020b9030Entry *unk_68;
    /* 0x6C */ u8 unk_6C[0x10];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ u8 unk_80[0x2C];
    /* 0xAC */ u16 unk_AC;
    /* 0xAE */ u16 unk_AE;
} Func020b9030Obj;

u32 func_020b9030(void *arg0) {
    Func020b9030Obj *obj = arg0;
    s32 i;
    u16 n;
    Func020b9030Entry *p;
    Func020b9030Entry *base;
    u16 c;
    u32 r;
    u32 flag;

    flag = (u32) (obj->unk_AC << 0x1A) >> 0x1F;
    if (flag != 0) {
        return flag;
    }
    n = obj->unk_AE;
    i = 0;
    if ((s32) n <= 0) {
        return flag;
    }
    base = obj->unk_68;
    p    = base;
    do {
        c = p->unk_00;
        if (c == 0x74) {
            Func020b9030File *file   = obj->unk_5C;
            Func020b9030Block *block = (Func020b9030Block *) ((u8 *) file + file->unk_0E);
            func_020b8e94(&obj->unk_7C, base[i].unk_02, (u8 *) file + block->unk_0C, 0);
            func_020ee640(obj->unk_04, obj->unk_7C);
            r           = obj->unk_AC | 0x20;
            obj->unk_AC = r;
            return r;
        }
        i += 1;
        p += 1;
    } while (i < (s32) n);
    return c;
}
