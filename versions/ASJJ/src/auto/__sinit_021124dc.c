/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_02139a94[];
extern u8 data_02139a88[];
void func_020bb6a8(void *);
void func_020bb68c(void);
void func_02111974(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021124dc(void) {
    func_020bb6a8(data_02139a94);
    func_02111974(data_02139a94, func_020bb68c, data_02139a88);
}
