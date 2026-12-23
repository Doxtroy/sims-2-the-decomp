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

extern s32 data_0213e584;
extern s32 data_0213e588;
extern Curve data_02133428;
extern Curve data_02133434;
extern Curve data_02133440;
extern Curve data_0213344c;
extern Curve data_02133458;
extern Curve data_02133464;
extern Curve data_02133470;
extern Curve data_0213347c;
extern Curve data_02133488;
extern Curve data_0213e58c;
extern Entry data_02133494[12];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_02116e70(void) {
    data_0213e584           = -0x1000;
    data_0213e588           = 0x7FFFFFFF;
    data_02133458.value     = 0;
    data_0213344c.value     = 0x999;
    data_02133464.value     = 0x800;
    data_02133470.value     = 0xC00;
    data_0213347c.value     = 0x666;
    data_02133428.value     = 0xB33;
    data_02133434.value     = 0x666;
    data_0213e58c.value     = 0xCCC;
    data_02133488.value     = 0xB33;
    data_02133440.value     = 0x800;
    data_02133494[0].value  = 0x7FFFFFFF;
    data_02133494[1].value  = 0x7FFFFFFF;
    data_02133494[2].value  = 0x7FFFFFFF;
    data_02133494[3].value  = 0x7FFFFFFF;
    data_02133494[4].value  = 0x7FFFFFFF;
    data_02133494[5].value  = 0x7FFFFFFF;
    data_02133494[6].value  = 0x7FFFFFFF;
    data_02133494[7].value  = 0x7FFFFFFF;
    data_02133494[8].value  = 0x7FFFFFFF;
    data_02133494[9].value  = 0x7FFFFFFF;
    data_02133494[10].value = 0x7FFFFFFF;
    data_02133494[11].value = 0x7FFFFFFF;
}
