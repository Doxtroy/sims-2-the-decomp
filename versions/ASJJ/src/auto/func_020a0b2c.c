/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x24];
    s32 x24;
    s32 x28;
} S;
void func_0204450c(s32);
void func_02046830(void *);
void func_02046858(S *);
void func_020d50f0(s32);
extern u8 *data_0213df5c;
extern S *data_0213e200;
extern void *data_0213e204;
extern void *data_0213e208;

void func_020a0b2c(void) {
    *(s32 *) (data_0213df5c + 0x46a4) = data_0213e200->x24;
    if (data_0213e200->x28 != -1) {
        func_020d50f0(data_0213e200->x28);
        data_0213e200->x28 = -1;
    }
    func_02046858(data_0213e200);
    data_0213e200 = NULL;
    func_02046830(data_0213e204);
    data_0213e204 = 0;
    func_02046830(data_0213e208);
    data_0213e208 = 0;
    func_0204450c(0x9B8);
}
