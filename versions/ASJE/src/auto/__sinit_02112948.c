/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213ad78[];
extern u8 data_0213ad6c[];
void func_02048f6c(void *);
void func_02048f04(void);
void func_02111d4c(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112948(void) {
    func_02048f6c(data_0213ad78);
    func_02111d4c(data_0213ad78, func_02048f04, data_0213ad6c);
}
