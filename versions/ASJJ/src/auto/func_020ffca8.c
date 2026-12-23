/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef void (*InitFunc)(void);
typedef struct {
    u32 id;
    u8 *ram_address;
    u32 ram_size;
    u32 bss_size;
    InitFunc *sinit_init;
    InitFunc *sinit_init_end;
    u32 file_id;
    u8 pad[3];
    u8 flag;
} Ovl;

typedef struct {
    u8 d[20];
} Digest;

u32 func_0210017c(Ovl *);
s32 func_020ffda8(Digest *digest, u8 *addr, u32 size);
void func_020fc6c8(u8 *addr, s32 v, u32 size);
void func_020fba08(void);
void func_02000914(u8 *);
void func_020fa980(u8 *, u32);
extern Digest data_02138cf0[];
extern Digest data_02138cf0_end[];

void func_020ffca8(Ovl *p) {
    u32 size = func_0210017c(p);
    if (*(volatile u16 *) 0x027ffc40 == 2) {
        s32 ret = 0;
        if (p->flag & 2) {
            if (p->id < (u32) (data_02138cf0_end - data_02138cf0)) {
                ret = func_020ffda8(&data_02138cf0[p->id], p->ram_address, size);
            }
        }
        if (ret == 0) {
            func_020fc6c8(p->ram_address, 0, size);
            func_020fba08();
            return;
        }
    }
    if (p->flag & 1) {
        func_02000914(p->ram_address + size);
    }
    func_020fa980(p->ram_address, p->ram_size);
    {
        InitFunc *q = p->sinit_init;
        InitFunc *e = p->sinit_init_end;
        for (; q < e; q++) {
            if (*q) {
                (*q)();
            }
        }
    }
}
