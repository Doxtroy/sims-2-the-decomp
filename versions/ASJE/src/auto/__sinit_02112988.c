/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213d614[];
extern u8 data_0213d5fc[];
void func_020459c4(void *);
void func_0204c044(void);
void func_02111d4c(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112988(void) {
    func_020459c4(data_0213d614);
    func_02111d4c(data_0213d614, func_0204c044, data_0213d5fc);
}
