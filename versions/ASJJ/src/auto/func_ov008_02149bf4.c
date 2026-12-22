/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x9c];
    s32 fa4;
} G;
typedef struct {
    u8 buf[0x300];
    u8 f300;
    u8 f301;
} Ent;

s32 func_0204ded0(s32, s32, s32, s32, s32);
s32 func_0204e1cc(s32, s32, s32, s32);
void func_0204e588(s32, s32, s32, s32, Ent *, s32, s32, void (*)(void));
void func_0205890c(s32);
extern s32 data_02139a84;
extern G data_0213d290;
extern s32 data_0213d348;
extern Ent data_0213e238[];
extern s8 data_ov008_0214ad28;
extern s32 data_ov008_0214ad2c;

void func_ov008_02149bf4(void) {
    if (data_ov008_0214ad2c == 0) {
        if (func_0204ded0(data_0213d348, 0, data_0213d290.fa4, 0, data_0213d290.f4) == 0) {
            data_ov008_0214ad28 = 1;
            func_0205890c(data_02139a84);
            return;
        }
    }
    while (data_ov008_0214ad2c < 6) {
        if (func_0204e1cc(data_0213d348, 1, data_0213d290.fa4, data_ov008_0214ad2c) != 0) {
            func_0204e588(data_0213d348, 1, data_0213d290.fa4, data_ov008_0214ad2c, &data_0213e238[data_ov008_0214ad2c], 0x302,
                          0, func_ov008_02149bf4);
            data_ov008_0214ad2c++;
            return;
        }
        data_0213e238[data_ov008_0214ad2c].f300 = 0;
        data_ov008_0214ad2c++;
    }
    func_0205890c(data_02139a84);
}
