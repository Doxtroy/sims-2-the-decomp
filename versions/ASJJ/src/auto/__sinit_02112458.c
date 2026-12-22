/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139e90 {
    u8 unk0;
    u8 unk1;
    u8 buffer[8];
} Unk02139e90;

extern Unk02139e90 data_02139970;
extern Unk02139e90 *data_0213996c;
void func_02046398(void *, s32, u32);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112458(void) {
    data_02139970.unk0 = 0;
    data_0213996c      = &data_02139970;
    func_02046398(data_02139970.buffer, 0, 8);
}
