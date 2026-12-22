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

void func_0203e3d4(void);
void func_02042af0(u32 *, u32 *);
u32 *func_02042e38(s32, u16, s32);
void func_02042ee0(s32, u16, s32, s32, u32 *);
void func_02043244(s32 *, s32, u16 *);
s32 func_02044388(s32);
void func_020464b0(u32 *);
u32 *func_0204660c(u32, s32, s32);
void func_020fa980(u32 *, u32);
void func_020fcad0(void);
void func_020fcae8(void);
s32 func_020ff244(FSFile *, u32, s32);
u32 func_020ff2b0(FSFile *, void *, u32);
void func_020ff2d0(FSFile *);
s32 func_02103c48(void);
extern s32 data_021392cc;
extern s32 data_02139784;
extern u32 data_02139788;
extern Hdr data_0213978c;
extern s32 data_027e0004;
extern FSFile data_027e007c;

static inline void Check(void) {
    s32 t;
    if (data_027e0004 & 0x40000000) {
        func_020fcae8();
        t = func_02103c48();
        func_020fcad0();
        if (t != data_021392cc) {
            func_0203e3d4();
            for (;;) {
            }
        }
    }
}

u8 func_02043eb4(u16 arg0, s32 arg1, s32 arg2, u32 **arg3) {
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

    map    = data_02139784;
    key    = arg0;
    result = 0;
    func_02043244(&it, map, &key);
    cur = it;
    if (cur == func_02044388(map + 4)) {
        buf2 = NULL;
        if (data_027e007c.busy == 1) {
            if (data_027e007c.stat & 1) {
                open = 1;
            } else {
                open = 0;
            }
            if (open != 0) {
                func_020ff2d0(&data_027e007c);
            }
            data_027e007c.busy = 0;
        }
        data_027e007c.busy = 1;
        if (func_020ff244(&data_027e007c, arg0 * 4, 0) == 0) {
            ok = 0;
            goto done;
        }
        if (func_020ff2b0(&data_027e007c, &data_0213978c, 8) != 8) {
            ok = 0;
            goto done;
        }
        start              = data_0213978c.start;
        data_027e007c.busy = 0;
        size               = data_0213978c.end - start;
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
        if (func_020ff244(&data_027e007c, start, 0) == 0) {
            Check();
            return 0;
        }
        if (arg2 != 0) {
            if (func_020ff2b0(&data_027e007c, &data_02139788, 4) != 4) {
                Check();
                return 0;
            }
            if (func_020ff244(&data_027e007c, start, 0) == 0) {
                Check();
                return 0;
            }
            buf2 = func_0204660c(data_02139788 >> 8, 3, 4);
            if (buf2 == NULL) {
                Check();
            }
        }
        *arg3 = func_0204660c(size, 3, 4);
        if (*arg3 != NULL) {
            func_020fa980(*arg3, size);
            n = func_020ff2b0(&data_027e007c, *arg3, size);
            Check();
            if (n < size) {
                func_020464b0(*arg3);
                *arg3 = NULL;
                Check();
                return 0;
            }
            if (arg2 != 0 && buf2 != NULL) {
                func_02042af0(*arg3, buf2);
                func_020464b0(*arg3);
                *arg3 = buf2;
            }
            data_027e007c.busy = 0;
            func_02042ee0(data_02139784, arg0, arg1 != 0, arg2 != 0, *arg3);
            result = 1;
        } else {
            Check();
        }
    } else {
        *arg3  = func_02042e38(data_02139784, arg0, arg1 != 0);
        result = 2;
    }
    return result;
}
