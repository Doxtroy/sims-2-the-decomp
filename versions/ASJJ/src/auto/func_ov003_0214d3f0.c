/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK func_0210a260();
void func_02089c40(void *a);
void func_02046a6c(void *a, void *b);
void func_02046858(void *a);
extern u8 data_ov003_02150674;
extern u8 data_ov003_021504ec;
extern u8 data_0213df5c;

void *func_ov003_0214d3f0(u8 *arg0) {
    u8 *temp_r5;
    u8 *temp_r4;
    s32 i;

    temp_r5            = arg0;
    temp_r4            = arg0 + 0x70;
    *(void **) temp_r5 = (void *) &data_ov003_02150674;
    if (func_0210a260(temp_r4) != 0) {
        for (i = 0; i < 0x10; i++) {
            *(s8 *) (*(u8 **) &data_0213df5c + i + 0x53) = *(s8 *) (temp_r4 + i);
        }
    }
    func_02089c40(temp_r5 + 0x14);
    *(void **) temp_r5 = (void *) &data_ov003_021504ec;
    func_02046a6c(temp_r5 + 8, (void *) &data_ov003_021504ec);
    func_02046858(temp_r5);
    return temp_r5;
}
