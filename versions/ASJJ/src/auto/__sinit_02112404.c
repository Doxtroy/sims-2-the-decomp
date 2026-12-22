/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213971c[];
extern u8 data_02139710[];
void func_02111b30(void *, s32, s32, void (*)(void), void (*)(void));
void func_02111974(void *, void *, void *);
void func_0203f5ac(void);
void func_0203f9bc(void);
void func_0203f998(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112404(void) {
    func_02111b30(data_0213971c, 2, 0x34, func_0203f5ac, func_0203f9bc);
    func_02111974(NULL, func_0203f998, data_02139710);
}
