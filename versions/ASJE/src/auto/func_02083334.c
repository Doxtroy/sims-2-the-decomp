/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 id;
    u16 bit;
    void *arg;
} UnlockEntry;

typedef struct {
    u8 pad_00[0xc];
    u16 unlocks;
} Profile;

typedef struct {
    Profile *current;
    u8 pad_04[0x98];
    s32 index;
} SaveState;

typedef struct {
    u8 pad_00[0x47a4];
    u32 unlocks;
} Game;

typedef struct {
    u8 pad_00[0xe38];
    s32 message;
    s32 param;
    u8 done;
} Screen;

extern UnlockEntry data_02121d18[12];
extern SaveState data_0213d670;
extern Game *data_0213e2f4;
extern Screen *data_02139e64;

void *func_020521e0(void *);
void func_02050988(void);

static inline u32 GetUnlocks(void) {
    u32 *p   = &data_0213e2f4->unlocks;
    u32 mask = *p;

    if (data_0213d670.index != -1) {
        mask |= data_0213d670.current->unlocks;
    }
    return mask;
}

static inline int IsBitSet(u32 mask, u32 bit) {
    return (mask & (1 << bit)) != 0;
}

static inline void Unlock(u32 bit) {
    u32 *p = &data_0213e2f4->unlocks;

    *p |= 1 << bit;
}

void func_02083334(u32 a0, u32 id) {
    int i;
    Screen *s;

    for (i = 0; i < 12; i++) {
        if (id == data_02121d18[i].id) {
            break;
        }
    }
    if (i >= 12) {
        return;
    }
    if (IsBitSet(GetUnlocks(), (u32) data_02121d18[i].bit)) {
        return;
    }
    Unlock(data_02121d18[i].bit);
    func_020521e0(data_02121d18[i].arg);
    func_02050988();
    s          = data_02139e64;
    s->message = 0x995;
    s->param   = -1;
    s->done    = 0;
}
