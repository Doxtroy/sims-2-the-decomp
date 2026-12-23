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

u32 func_02100690(Ovl *);
s32 func_021002bc(Digest *digest, u8 *addr, u32 size);
void func_020fcbdc(u8 *addr, s32 v, u32 size);
void func_020fbf1c(void);
void func_02000914(u8 *);
void func_020fae94(u8 *, u32);
extern Digest data_02139204[];
extern Digest data_02139204_end[];

void func_021001bc(Ovl *p) {
    u32 size = func_02100690(p);
    if (*(volatile u16 *) 0x027ffc40 == 2) {
        s32 ret = 0;
        if (p->flag & 2) {
            if (p->id < (u32) (data_02139204_end - data_02139204)) {
                ret = func_021002bc(&data_02139204[p->id], p->ram_address, size);
            }
        }
        if (ret == 0) {
            func_020fcbdc(p->ram_address, 0, size);
            func_020fbf1c();
            return;
        }
    }
    if (p->flag & 1) {
        func_02000914(p->ram_address + size);
    }
    func_020fae94(p->ram_address, p->ram_size);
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
