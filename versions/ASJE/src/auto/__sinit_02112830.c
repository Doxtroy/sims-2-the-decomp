/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139e90 {
    u8 unk0;
    u8 unk1;
    u8 buffer[8];
} Unk02139e90;

extern Unk02139e90 data_02139d50;
extern Unk02139e90 *data_02139d4c;
void func_0204630c(void *, s32, u32);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112830(void) {
    data_02139d50.unk0 = 0;
    data_02139d4c      = &data_02139d50;
    func_0204630c(data_02139d50.buffer, 0, 8);
}
