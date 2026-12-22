/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213a998[];
extern u8 data_0213a98c[];
void func_02048ff8(void *);
void func_02048f90(void);
void func_02111974(void *, void *, void *);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02112570(void) {
    func_02048ff8(data_0213a998);
    func_02111974(data_0213a998, func_02048f90, data_0213a98c);
}
