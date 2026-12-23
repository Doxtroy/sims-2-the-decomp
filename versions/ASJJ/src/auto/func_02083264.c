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
    u8 pad_00[0x47ac];
    u32 unlocks;
} Game;

typedef struct {
    u8 pad_00[0xe38];
    s32 message;
    s32 param;
    u8 done;
} Screen;

extern UnlockEntry data_02121980[12];
extern SaveState data_0213d290;
extern Game *data_0213df5c;
extern Screen *data_02139a84;

void *func_020524a8(void *);
void func_0205099c(void);

static inline u32 GetUnlocks(void) {
    u32 *p   = &data_0213df5c->unlocks;
    u32 mask = *p;

    if (data_0213d290.index != -1) {
        mask |= data_0213d290.current->unlocks;
    }
    return mask;
}

static inline int IsBitSet(u32 mask, u32 bit) {
    return (mask & (1 << bit)) != 0;
}

static inline void Unlock(u32 bit) {
    u32 *p = &data_0213df5c->unlocks;

    *p |= 1 << bit;
}

void func_02083264(u32 a0, u32 id) {
    int i;
    Screen *s;

    for (i = 0; i < 12; i++) {
        if (id == data_02121980[i].id) {
            break;
        }
    }
    if (i >= 12) {
        return;
    }
    if (IsBitSet(GetUnlocks(), (u32) data_02121980[i].bit)) {
        return;
    }
    Unlock(data_02121980[i].bit);
    func_020524a8(data_02121980[i].arg);
    func_0205099c();
    s          = data_02139a84;
    s->message = 0x995;
    s->param   = -1;
    s->done    = 0;
}
