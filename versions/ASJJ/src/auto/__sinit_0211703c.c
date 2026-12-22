/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_0213fcec[3];
extern u8 data_0213fce0[];
void func_02111974(void *, void *, void *);
void func_020c8c4c(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211703c(void) {
    data_0213fcec[0] = 0;
    data_0213fcec[1] = 0;
    data_0213fcec[2] = 0;
    func_02111974(data_0213fcec, func_020c8c4c, data_0213fce0);
}
