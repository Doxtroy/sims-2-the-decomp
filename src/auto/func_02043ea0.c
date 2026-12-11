/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FSFile {
    u8 unk_00[0xC];
    u32 stat;
    u8 unk_10[0x35];
    u8 busy;
} FSFile;

typedef struct Hdr {
    u32 start;
    u32 end;
} Hdr;

void func_0203e3a0(void);
void func_02042adc(u32 *, u32 *);
u32 *func_02042e24(s32, u16, s32);
void func_02042ecc(s32, u16, s32, s32, u32 *);
void func_02043230(s32 *, s32, u16 *);
s32 func_02044374(s32);
void func_0204649c(u32 *);
u32 *func_020465f8(u32, s32, s32);
void func_020fae94(u32 *, u32);
void func_020fcfe4(void);
void func_020fcffc(void);
s32 func_020ff758(FSFile *, u32, s32);
u32 func_020ff7c4(FSFile *, void *, u32);
void func_020ff7e4(FSFile *);
s32 func_0210415c(void);
extern s32 data_021397ec;
extern s32 data_02139ca4;
extern u32 data_02139ca8;
extern Hdr data_02139cac;
extern s32 data_027e0004;
extern FSFile data_027e007c;

static inline void Check(void) {
    s32 t;
    if (data_027e0004 & 0x40000000) {
        func_020fcffc();
        t = func_0210415c();
        func_020fcfe4();
        if (t != data_021397ec) {
            func_0203e3a0();
            for (;;) {
            }
        }
    }
}

u8 func_02043ea0(u16 arg0, s32 arg1, s32 arg2, u32 **arg3) {
    s32 map;
    s32 it;
    s32 cur;
    u16 key;
    u32 *buf2;
    u32 start;
    u32 size;
    u32 n;
    s32 ok;
    u8 open;
    u8 result;

    map    = data_02139ca4;
    key    = arg0;
    result = 0;
    func_02043230(&it, map, &key);
    cur = it;
    if (cur == func_02044374(map + 4)) {
        buf2 = NULL;
        if (data_027e007c.busy == 1) {
            if (data_027e007c.stat & 1) {
                open = 1;
            } else {
                open = 0;
            }
            if (open != 0) {
                func_020ff7e4(&data_027e007c);
            }
            data_027e007c.busy = 0;
        }
        data_027e007c.busy = 1;
        if (func_020ff758(&data_027e007c, arg0 * 4, 0) == 0) {
            ok = 0;
            goto done;
        }
        if (func_020ff7c4(&data_027e007c, &data_02139cac, 8) != 8) {
            ok = 0;
            goto done;
        }
        start              = data_02139cac.start;
        data_027e007c.busy = 0;
        size               = data_02139cac.end - start;
        if (start == (u32) -1) {
            Check();
        }
        ok = 1;
    done:
        if (ok == 0) {
            Check();
            return 0;
        }
        data_027e007c.busy = 1;
        if (func_020ff758(&data_027e007c, start, 0) == 0) {
            Check();
            return 0;
        }
        if (arg2 != 0) {
            if (func_020ff7c4(&data_027e007c, &data_02139ca8, 4) != 4) {
                Check();
                return 0;
            }
            if (func_020ff758(&data_027e007c, start, 0) == 0) {
                Check();
                return 0;
            }
            buf2 = func_020465f8(data_02139ca8 >> 8, 3, 4);
            if (buf2 == NULL) {
                Check();
            }
        }
        *arg3 = func_020465f8(size, 3, 4);
        if (*arg3 != NULL) {
            func_020fae94(*arg3, size);
            n = func_020ff7c4(&data_027e007c, *arg3, size);
            Check();
            if (n < size) {
                func_0204649c(*arg3);
                *arg3 = NULL;
                Check();
                return 0;
            }
            if (arg2 != 0 && buf2 != NULL) {
                func_02042adc(*arg3, buf2);
                func_0204649c(*arg3);
                *arg3 = buf2;
            }
            data_027e007c.busy = 0;
            func_02042ecc(data_02139ca4, arg0, arg1 != 0, arg2 != 0, *arg3);
            result = 1;
        } else {
            Check();
        }
    } else {
        *arg3  = func_02042e24(data_02139ca4, arg0, arg1 != 0);
        result = 2;
    }
    return result;
}
