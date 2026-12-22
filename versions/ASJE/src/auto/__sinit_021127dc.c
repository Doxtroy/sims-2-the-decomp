/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02139afc[];
extern u8 data_02139af0[];
void func_02111f08(void *, s32, s32, void (*)(void), void (*)(void));
void func_02111d4c(void *, void *, void *);
void func_0203f4cc(void);
void func_0203f8dc(void);
void func_0203f8b8(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021127dc(void) {
    func_02111f08(data_02139afc, 2, 0x34, func_0203f4cc, func_0203f8dc);
    func_02111d4c(NULL, func_0203f8b8, data_02139af0);
}
