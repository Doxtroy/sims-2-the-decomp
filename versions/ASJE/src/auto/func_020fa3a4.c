/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* SDK_SYS_STACKSIZE (0x400), SDK_IRQ_STACKSIZE (0x800) and data_027e20e0 are absolute linker symbols
   (config/eu/arm9/lcf_symbols.txt). */

typedef struct OSThread {
    u8 pad0[0x64];
    s32 state;
    struct OSThread *next;
    u32 id;
    u32 priority;
    void *profiler;
    u8 pad78[0x84 - 0x78];
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    u16 x90;
    u16 pad92;
} OSThread;

typedef struct {
    u16 isNeedRescheduling;
    u16 irqDepth;
    u16 x4;
    u16 pad6;
    OSThread *current;
    OSThread *list;
    void *switchCallback;
    OSThread *entry[16];
} OSThreadInfo;

extern s32 data_02145eac;
extern OSThreadInfo data_02145eb4;
extern OSThread *data_02145ebc;
extern OSThread **data_02145ea8;
extern OSThread data_02145f9c;
extern OSThread data_02145f08;
extern u32 data_021460f8[];
void data_027e0000(void);
extern void SDK_SYS_STACKSIZE(void);
extern void SDK_IRQ_STACKSIZE(void);
extern char data_027e20e0[];
void func_020f9ea4(void *);
void func_020f9eb8(void *);
void func_020fa29c(OSThread *t, void (*f)(void *), void *arg, void *stack, u32 size, u32 prio);

void func_020fa3a4(void) {
    s32 i;
    void *stackLo;

    if (data_02145eac) {
        return;
    }
    data_02145eac = 1;
    for (i = 0; i < 16; i++) {
        data_02145eb4.entry[i] = 0;
    }
    data_02145ea8          = &data_02145ebc;
    data_02145f9c.priority = 16;
    data_02145f9c.id       = 0;
    data_02145f9c.state    = 1;
    data_02145f9c.next     = 0;
    data_02145f9c.profiler = 0;
    data_02145eb4.current = data_02145eb4.list = data_02145eb4.entry[0] = &data_02145f9c;
    stackLo                                                             = ((u32) SDK_SYS_STACKSIZE == 0)
                                                                              ? (void *) ((u32) data_027e20e0 - (u32) SDK_SYS_STACKSIZE)
                                                                              : (void *) (((u32) data_027e0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE) - (u32) SDK_SYS_STACKSIZE);
    data_02145f9c.stackBottom                          = ((u32) data_027e0000 + 0x3f80 - (u32) SDK_IRQ_STACKSIZE);
    data_02145f9c.stackTop                             = (u32) stackLo;
    data_02145f9c.stackWarningOffset                   = 0;
    *(u32 *) (data_02145f9c.stackBottom - sizeof(u32)) = 0xfddb597d;
    *(u32 *) data_02145f9c.stackTop                    = 0x7bf9dd5b;
    data_02145f9c.x90                                  = 0;
    data_02145eb4.irqDepth                             = 16;
    data_02145eb4.isNeedRescheduling                   = 0;
    data_02145eb4.x4                                   = 0;
    *(OSThreadInfo **) 0x027fffa0                      = &data_02145eb4;
    func_020f9eb8(0);
    func_020fa29c(&data_02145f08, func_020f9ea4, 0, data_021460f8, 200, 31);
    data_02145f08.priority = 32;
    data_02145f08.state    = 1;
}
