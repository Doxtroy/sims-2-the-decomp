/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_02140084[3];
extern u8 data_02140078[];
void func_02111d4c(void *, void *, void *);
void func_020c909c(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02117414(void) {
    data_02140084[0] = 0;
    data_02140084[1] = 0;
    data_02140084[2] = 0;
    func_02111d4c(data_02140084, func_020c909c, data_02140078);
}
