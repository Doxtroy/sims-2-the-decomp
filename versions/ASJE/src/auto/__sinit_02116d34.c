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

extern s32 data_0213e444;
extern s32 data_0213e448;
extern Curve data_021332e8;
extern Curve data_021332f4;
extern Curve data_02133300;
extern Curve data_0213330c;
extern Curve data_02133318;
extern Curve data_02133324;
extern Curve data_02133330;
extern Curve data_0213333c;
extern Curve data_02133348;
extern Curve data_0213e44c;
extern Entry data_02133354[12];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116d34(void) {
    data_0213e444           = -0x1000;
    data_0213e448           = 0x7FFFFFFF;
    data_02133318.value     = 0;
    data_0213330c.value     = 0x999;
    data_02133324.value     = 0x800;
    data_02133330.value     = 0xC00;
    data_0213333c.value     = 0x666;
    data_021332e8.value     = 0xB33;
    data_021332f4.value     = 0x666;
    data_0213e44c.value     = 0xCCC;
    data_02133348.value     = 0xB33;
    data_02133300.value     = 0x800;
    data_02133354[0].value  = 0x7FFFFFFF;
    data_02133354[1].value  = 0x7FFFFFFF;
    data_02133354[2].value  = 0x7FFFFFFF;
    data_02133354[3].value  = 0x7FFFFFFF;
    data_02133354[4].value  = 0x7FFFFFFF;
    data_02133354[5].value  = 0x7FFFFFFF;
    data_02133354[6].value  = 0x7FFFFFFF;
    data_02133354[7].value  = 0x7FFFFFFF;
    data_02133354[8].value  = 0x7FFFFFFF;
    data_02133354[9].value  = 0x7FFFFFFF;
    data_02133354[10].value = 0x7FFFFFFF;
    data_02133354[11].value = 0x7FFFFFFF;
}
