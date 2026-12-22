/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 f0;
    u8 pad1[8];
    s8 f9;
    s8 fa;
    u8 pad2[0x2d - 0xb];
    u8 f2d;
} S;

extern S *data_0213f834;
extern u8 data_02126600[][4][4][8][8];
extern u16 data_0212652c[];
extern u16 data_0212650c[];
extern u16 data_021264cc[];
void func_020b71e0(u8, u8, u16 *, u8);

void func_020b78f8(void) {
    u8 i;
    u8 j;
    u8 c;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            c = data_02126600[data_0213f834->f0][data_0213f834->fa][data_0213f834->f9][j][i];
            if (c != 2 && c != 3 && c != 4) {
                func_020b71e0(i << 4, j << 4, data_0212650c, c);
            } else if (c == 3 && data_0213f834->f2d == 0) {
                func_020b71e0(i << 4, j << 4, data_0212652c, 2);
            } else if (c == 4 && data_0213f834->f2d != 0) {
                func_020b71e0(i << 4, j << 4, data_021264cc, 2);
            }
        }
    }
}
