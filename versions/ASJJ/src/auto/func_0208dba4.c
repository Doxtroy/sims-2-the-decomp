/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *data_0213df5c;
void func_02050948(s32 n);
void func_0208aebc(s32 v);

void func_0208dba4(u8 *arg0) {
    s32 n;
    s32 i;
    s32 count;
    u8 *g;

    n     = 0;
    g     = data_0213df5c;
    count = *(s32 *) (g + 0x2164);
    for (i = 0; i < count; i++) {
        if (((u16 *) (g + 0x28))[i] == 0x131) {
            n++;
        }
    }
    func_02050948(n);
    func_0208aebc(*(u16 *) (*(u8 **) (arg0 + 4) + 0xA));
}
