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

s32 func_0204debc(s32, s32, s32, s32, s32);
s32 func_0204e1b8(s32, s32, s32, s32);
void func_0204e574(s32, s32, s32, s32, Ent *, s32, s32, void (*)(void));
void func_02058684(s32);
extern s32 data_02139e64;
extern G data_0213d670;
extern s32 data_0213d728;
extern Ent data_0213e5d0[];
extern s8 data_ov008_0214b0c8;
extern s32 data_ov008_0214b0cc;

void func_ov008_02149f94(void) {
    if (data_ov008_0214b0cc == 0) {
        if (func_0204debc(data_0213d728, 0, data_0213d670.fa4, 0, data_0213d670.f4) == 0) {
            data_ov008_0214b0c8 = 1;
            func_02058684(data_02139e64);
            return;
        }
    }
    while (data_ov008_0214b0cc < 6) {
        if (func_0204e1b8(data_0213d728, 1, data_0213d670.fa4, data_ov008_0214b0cc) != 0) {
            func_0204e574(data_0213d728, 1, data_0213d670.fa4, data_ov008_0214b0cc, &data_0213e5d0[data_ov008_0214b0cc], 0x302,
                          0, func_ov008_02149f94);
            data_ov008_0214b0cc++;
            return;
        }
        data_0213e5d0[data_ov008_0214b0cc].f300 = 0;
        data_ov008_0214b0cc++;
    }
    func_02058684(data_02139e64);
}
