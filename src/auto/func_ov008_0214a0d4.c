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

s32 func_0204df34(s32, s32, s32, s32, s32);
s32 func_0204e230(s32, s32, s32, s32);
void func_0204e5ec(s32, s32, s32, s32, Ent *, s32, s32, void (*)(void));
void func_020586fc(s32);
extern s32 data_02139fa4;
extern G data_0213d7b0;
extern s32 data_0213d868;
extern Ent data_0213e710[];
extern s8 data_ov008_0214b208;
extern s32 data_ov008_0214b20c;

void func_ov008_0214a0d4(void) {
    if (data_ov008_0214b20c == 0) {
        if (func_0204df34(data_0213d868, 0, data_0213d7b0.fa4, 0, data_0213d7b0.f4) == 0) {
            data_ov008_0214b208 = 1;
            func_020586fc(data_02139fa4);
            return;
        }
    }
    while (data_ov008_0214b20c < 6) {
        if (func_0204e230(data_0213d868, 1, data_0213d7b0.fa4, data_ov008_0214b20c) != 0) {
            func_0204e5ec(data_0213d868, 1, data_0213d7b0.fa4, data_ov008_0214b20c, &data_0213e710[data_ov008_0214b20c], 0x302,
                          0, func_ov008_0214a0d4);
            data_ov008_0214b20c++;
            return;
        }
        data_0213e710[data_ov008_0214b20c].f300 = 0;
        data_ov008_0214b20c++;
    }
    func_020586fc(data_02139fa4);
}
