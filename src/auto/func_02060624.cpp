/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 kind;
    u8 pad[3];
} Item;

typedef struct {
    Item items[21];
    s32 count;
} Group;

typedef struct {
    u8 pad[0x41f8];
    Group groups[1];
} Game;

extern "C" {
extern Game *data_0213e434;

s32 func_02077db4(s32, s32);
s32 func_02073f8c(s32);
s32 func_0204cbb4(s32, s32);
void func_02060624(s32 arg0);
}

void func_02060624(s32 arg0) {
    s32 g;
    s32 i;
    u8 c;

    g = func_02073f8c(*(s32 *) func_02077db4((s32) data_0213e434 + 0x21dc, arg0));
    for (i = 0; i < data_0213e434->groups[g].count; i++) {
        c = data_0213e434->groups[g].items[i].kind;
        if (c >= 0x80 && c <= 0x87) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x80, 0x87);
        } else if (c >= 0x88 && c <= 0x8f) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x88, 0x8f);
        } else if (c >= 0x90 && c <= 0x94) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x90, 0x94);
        } else if (c >= 0x96 && c <= 0x9a) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x96, 0x9a);
        } else if (c >= 0x9b && c <= 0x9f) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x9b, 0x9f);
        } else if (c >= 0xb9 && c <= 0xc3) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xb9, 0xc3);
            if ((data_0213e434->groups[g].items[i].kind - 0xb9) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xba && c <= 0xc4) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xba, 0xc4);
            if ((data_0213e434->groups[g].items[i].kind - 0xba) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xc5 && c <= 0xcf) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xc5, 0xcf);
            if ((data_0213e434->groups[g].items[i].kind - 0xc5) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xc6 && c <= 0xd0) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xc6, 0xd0);
            if ((data_0213e434->groups[g].items[i].kind - 0xc6) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xd1 && c <= 0xdb) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xd1, 0xdb);
            if ((data_0213e434->groups[g].items[i].kind - 0xd1) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xd2 && c <= 0xdc) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xd2, 0xdc);
            if ((data_0213e434->groups[g].items[i].kind - 0xd2) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0xef && c <= 0xf4) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0xef, 0xf4);
        } else if (c >= 0x74 && c <= 0x7c) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x74, 0x7c);
            if ((data_0213e434->groups[g].items[i].kind - 0x74) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0x75 && c <= 0x7d) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x75, 0x7d);
            if ((data_0213e434->groups[g].items[i].kind - 0x75) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0x6a && c <= 0x72) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x6a, 0x72);
            if ((data_0213e434->groups[g].items[i].kind - 0x6a) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0x6b && c <= 0x73) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x6b, 0x73);
            if ((data_0213e434->groups[g].items[i].kind - 0x6b) % 2) {
                data_0213e434->groups[g].items[i].kind--;
            }
        } else if (c >= 0x59 && c <= 0x5b) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x6a, 0x5b);
        } else if (c >= 0x53 && c <= 0x58) {
            data_0213e434->groups[g].items[i].kind = func_0204cbb4(0x53, 0x58);
        }
    }
}
