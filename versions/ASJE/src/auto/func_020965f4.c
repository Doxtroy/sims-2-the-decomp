/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_02139e64;
extern u8 *data_0213e440;
extern u8 *data_0213e2f4;

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

void func_02083578(u8 *, s32);
void func_02048090(s32, s32, s32, s32, s32, s32);

s32 func_020965f4(u8 *arg0, s32 arg1) {
    Msg m;
    u8 c;

    func_02083578(data_0213e2f4 + 0x18, *(s32 *) (data_0213e440 + 0xf8));
    c = arg0[arg1 + 0x10];
    if (c == 0x62) {
        func_02048090(data_02139e64, 0, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x10, 1, 0, 0, 0);
    } else if (c == 0x5d) {
        m.s.f0   = 0;
        m.s.f1   = 0;
        m.s.c    = 0x2b;
        m.s.w    = 0x58;
        m.s.f2   = 0;
        m.s.type = 0xbb;
        m.s.a    = 0;
        m.s.b    = 0;
        func_02048090(data_02139e64, 0xe, 1, *(s32 *) (data_0213e440 + 0xf8), m.w[0], m.w[1]);
    } else {
        func_02048090(data_02139e64, 0, 0, 0, 0, 0);
        func_02048090(data_02139e64, 0x10, 1, 2, 0, 0);
    }
    return 6;
}
