/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213d234[];
extern u8 data_0213d21c[];
void func_02045a50(void *);
void func_0204c0c8(void);
void func_02111974(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021125b0(void) {
    func_02045a50(data_0213d234);
    func_02111974(data_0213d234, func_0204c0c8, data_0213d21c);
}
