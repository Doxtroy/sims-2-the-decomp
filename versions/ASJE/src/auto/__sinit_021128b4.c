/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02139e74[];
extern u8 data_02139e68[];
void func_020bbaac(void *);
void func_020bba90(void);
void func_02111d4c(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021128b4(void) {
    func_020bbaac(data_02139e74);
    func_02111d4c(data_02139e74, func_020bba90, data_02139e68);
}
