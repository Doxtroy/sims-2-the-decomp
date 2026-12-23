/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct ValueManager {
    void *vtable;
    char **names;
    s32 *values;
} ValueManager;

/* s32 ValueManager::GetById(s32 id) */
s32 _ZN12ValueManager7GetByIdEl(ValueManager *self, s32 id) {
    return self->values[id];
}
