/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

void func_020bcac8(void *);
void func_020bcaa8(void);
void func_02111974(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116f84(void) {
    func_020bcac8(data_0213f4c4);
    func_02111974(data_0213f4c4, func_020bcaa8, data_0213f4b8);
}
