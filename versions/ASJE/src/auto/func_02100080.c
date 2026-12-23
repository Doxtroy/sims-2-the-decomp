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

u32 func_02100554(Ovl *);
s32 func_02100180(Digest *digest, u8 *addr, u32 size);
void func_020fcaa0(u8 *addr, s32 v, u32 size);
void func_020fbde0(void);
void func_02000914(u8 *);
void func_020fad58(u8 *, u32);
extern Digest data_021390c4[];
extern Digest data_021390c4_end[];

void func_02100080(Ovl *p) {
    u32 size = func_02100554(p);
    if (*(volatile u16 *) 0x027ffc40 == 2) {
        s32 ret = 0;
        if (p->flag & 2) {
            if (p->id < (u32) (data_021390c4_end - data_021390c4)) {
                ret = func_02100180(&data_021390c4[p->id], p->ram_address, size);
            }
        }
        if (ret == 0) {
            func_020fcaa0(p->ram_address, 0, size);
            func_020fbde0();
            return;
        }
    }
    if (p->flag & 1) {
        func_02000914(p->ram_address + size);
    }
    func_020fad58(p->ram_address, p->ram_size);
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
