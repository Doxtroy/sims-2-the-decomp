/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point value first, constant data after it */
typedef struct Curve {
    s32 value;
    s32 unk4, unk8;
} Curve;

typedef struct Entry {
    s32 value;
    s32 unk4, unk8;
    Curve *curve;
} Entry;

extern s32 data_0213e0ac;
extern s32 data_0213e0b0;
extern Curve data_02132f14;
extern Curve data_02132f20;
extern Curve data_02132f2c;
extern Curve data_02132f38;
extern Curve data_02132f44;
extern Curve data_02132f50;
extern Curve data_02132f5c;
extern Curve data_02132f68;
extern Curve data_02132f74;
extern Curve data_0213e0b4;
extern Entry data_02132f80[12];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_0211695c(void) {
    data_0213e0ac           = -0x1000;
    data_0213e0b0           = 0x7FFFFFFF;
    data_02132f44.value     = 0;
    data_02132f38.value     = 0x999;
    data_02132f50.value     = 0x800;
    data_02132f5c.value     = 0xC00;
    data_02132f68.value     = 0x666;
    data_02132f14.value     = 0xB33;
    data_02132f20.value     = 0x666;
    data_0213e0b4.value     = 0xCCC;
    data_02132f74.value     = 0xB33;
    data_02132f2c.value     = 0x800;
    data_02132f80[0].value  = 0x7FFFFFFF;
    data_02132f80[1].value  = 0x7FFFFFFF;
    data_02132f80[2].value  = 0x7FFFFFFF;
    data_02132f80[3].value  = 0x7FFFFFFF;
    data_02132f80[4].value  = 0x7FFFFFFF;
    data_02132f80[5].value  = 0x7FFFFFFF;
    data_02132f80[6].value  = 0x7FFFFFFF;
    data_02132f80[7].value  = 0x7FFFFFFF;
    data_02132f80[8].value  = 0x7FFFFFFF;
    data_02132f80[9].value  = 0x7FFFFFFF;
    data_02132f80[10].value = 0x7FFFFFFF;
    data_02132f80[11].value = 0x7FFFFFFF;
}
