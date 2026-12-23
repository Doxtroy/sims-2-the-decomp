/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_ov003_02150674[];
extern u8 data_ov003_021504ec[];
extern u8 *data_0213df5c;
s32 func_0210a260(void *arg0);
void func_02089c40(void *arg0);
void func_02046a6c(void *arg0);

u8 *func_ov003_0214d478(u8 *p) {
    s8 *s;
    s32 i;

    s          = (s8 *) (p + 0x70);
    *(u8 **) p = data_ov003_02150674;
    if (func_0210a260(s) != 0) {
        for (i = 0; i < 0x10; i++) {
            (*(u8 **) &data_0213df5c)[i + 0x53] = s[i];
        }
    }
    func_02089c40(p + 0x14);
    *(u8 **) p = data_ov003_021504ec;
    func_02046a6c(p + 8);
    return p;
}
