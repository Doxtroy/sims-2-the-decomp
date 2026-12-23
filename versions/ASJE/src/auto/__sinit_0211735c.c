/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

void func_020bcecc(void *);
void func_020bceac(void);
void func_02111d4c(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211735c(void) {
    func_020bcecc(data_0213f85c);
    func_02111d4c(data_0213f85c, func_020bceac, data_0213f850);
}
