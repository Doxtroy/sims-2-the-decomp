/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Ent {
    s32 unk_00;
    s32 unk_04;
    u8 unk_08[0x8];
    s32 state;
    u8 unk_14[0x4];
    u16 unk_18;
    u8 type;
    u8 unk_1B;
    s8 unk_1C;
    u8 unk_1D[0x7];
    s32 unk_24;
    u8 unk_28[0x4];
} Ent;

typedef struct Act {
    u32 id;
    u16 target;
    u8 unk_06[0x3];
    u8 active;
    u8 unk_0A[0x42];
} Act;

typedef struct W {
    Ent ent[0x37];
    u8 unk_974[0x10];
    s32 unk_984;
    u8 unk_988[0xB0];
    Act act[10];
} W;

typedef struct Room {
    u8 unk_000[0x300];
    u8 flags;
    u8 unk_301;
} Room;

typedef struct Tb14 {
    u8 unk_00[0x8];
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A;
    u8 unk_0B[0x9];
} Tb14;

typedef struct G580 {
    u8 unk_000[0xF4];
    s32 unk_F4;
    u8 *unk_F8;
} G580;

s32 func_0204c934(s32);
s32 func_0204cbc0(s32, s32);
s32 func_0204e1cc(s32, s32, s32, s32);
s32 func_020733e0(u8 *);
s32 func_0207354c(u8 *, s32);
void func_020787ac(W *, u8, s32, u8);
u8 func_0207be3c(W *, s32);

extern s32 data_0211fd3c[];
extern s32 data_0211fd88[];
extern s32 data_0211fdd4[];
extern s32 data_0211fe2c[];
extern s32 data_0211fe84[];
extern Tb14 data_02121470[];
extern s8 data_02132404[];
extern u8 data_0213d290[];
extern s32 data_0213d348;
extern u8 *data_0213df5c;
extern G580 *data_0213e0a8;
extern Room data_0213e238[];

void func_02078e54(W *w, u8 idx) {
    u8 i;
    u8 type;
    u8 tries;
    u8 tries2;
    s32 ok;
    u32 id;
    Act *a;
    Ent *e;

    if (w->ent[0].unk_04 == data_0213e0a8->unk_F4) {
        return;
    }
    if (w->ent[idx].unk_24 != 0) {
        return;
    }
    for (i = 0; i < 10; i++) {
        if (w->act[i].active != 0 && idx == w->act[i].target) {
            if (w->act[i].id != 0x868) {
                if (w->act[i].id == 0x8B6) {
                    u8 o = func_0207be3c(w, idx);
                    if (o == 0x3F) {
                        o = 0x2D;
                    }
                    func_020787ac(w, o, 0x8F2, w->ent[o].type);
                    return;
                }
            } else {
                s32 r = 0x8F7;
                u8 t  = w->ent[idx].type;
                if (func_0204c934(0x32) != 0) {
                    r = 0x8FC;
                }
                func_020787ac(w, idx, r, t);
                return;
            }
        }
    }

    if (w->ent[idx].state == 5) {
        e     = &w->ent[(u32) idx];
        type  = w->ent[idx].type;
        tries = 0;
        ok    = 0;
        id    = 0x70F;
        while (tries < 5 && ok == 0) {
            u8 *p;
            ok = 1;
            tries++;
            p = data_0213df5c + 0x47f8;
            if (*(s32 *) (p + 4) == 9 && (u16) * (s32 *) (p + 8) == 0x13 && func_0204c934(0x32) != 0) {
                if (type == 1) {
                    id = func_0204c934(0x32) != 0 ? 0x8A7 : 0x8A3;
                } else if (type == 3) {
                    id = func_0204c934(0x32) != 0 ? 0x889 : 0x885;
                } else if (type == 4) {
                    id = func_0204c934(0x32) != 0 ? 0x8C5 : 0x8C1;
                } else if (type == 2) {
                    id = func_0204c934(0x32) != 0 ? 0x8E7 : 0x8E3;
                } else {
                    id = func_0204c934(0x32) != 0 ? 0x86A : 0x866;
                }
            }
            if (id == 0x70F) {
                if (type == 1) {
                    id = func_0204cbc0(0x894, 0x8B1);
                } else if (type == 3) {
                    id = func_0204cbc0(0x875, 0x893);
                } else if (type == 4) {
                    id = func_0204cbc0(0x8B2, 0x8CF);
                } else if (type == 2) {
                    id = func_0204cbc0(0x8D0, 0x8F1);
                } else {
                    id = func_0204cbc0(0x853, 0x874);
                }
            }
            switch (id) {
                case 0x895:
                    ok = 0;
                    break;
                case 0x87F: {
                    s32 x = 1;
                    Tb14 *t;
                    u8 b8;
                    u8 bA;
                    u16 k = *(u16 *) (data_0213e0a8->unk_F8 + 0xA);
                    if (k == 0x3A || k == 0x3C) {
                        x = 0;
                    }
                    t  = &data_02121470[e->unk_18];
                    bA = t->unk_0A;
                    b8 = t->unk_08;
                    if (x == b8 || bA == 0xFF) {
                        x = 0;
                    } else {
                        x = 1;
                    }
                    if (x == 0) {
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    break;
                }
                case 0x87E:
                case 0x897:
                case 0x89B:
                case 0x8B9:
                    if (e->unk_1C > 0) {
                        ok = 0;
                    } else {
                        ok = 1;
                    }
                    break;
                case 0x858:
                case 0x87A:
                case 0x8D5:
                    ok = 0;
                    for (i = 0; i < 6; i++) {
                        if (data_0213e238[i].flags & 1) {
                            ok = 1;
                            break;
                        }
                    }
                    break;
                case 0x859:
                    if (!(*(u32 *) data_0213df5c & 8)) {
                        ok = 0;
                    }
                    break;
                case 0x863:
                case 0x882:
                case 0x8A0:
                case 0x8BE:
                case 0x8E0:
                    if (w->unk_984 != 3) {
                        ok = 0;
                    }
                    break;
                case 0x865:
                case 0x884:
                case 0x8A2:
                case 0x8C0:
                case 0x8E2:
                    if (func_0207354c(data_0213df5c + 0x4200, 0x10) == 0 && func_0207354c(data_0213df5c + 0x4200, 0x1A) == 0) {
                        ok = 0;
                    }
                    break;
                case 0x857:
                case 0x879:
                case 0x8D4:
                    break;
            }
        }
        if (ok == 0) {
            return;
        }
        func_020787ac(w, (u8) w->ent[idx].unk_18, id, type);
    } else if (w->ent[idx].state == 3 || w->ent[idx].state == 10) {
        u8 type2;
        u32 id2;
        tries2 = 0;
        ok     = 0;
        type2  = w->ent[idx].type;
        while (tries2 < 5 && ok == 0) {
            s32 found;
            tries2++;
            if (type2 == 2) {
                id2 = data_0211fe84[func_0204cbc0(0, 0x16)];
            } else if (type2 == 4) {
                id2 = data_0211fd88[func_0204cbc0(0, 0x13)];
            } else if (type2 == 1) {
                id2 = data_0211fd3c[func_0204cbc0(0, 0x13)];
            } else if (type2 == 3) {
                id2 = data_0211fdd4[func_0204cbc0(0, 0x16)];
            } else {
                id2 = data_0211fe2c[func_0204cbc0(0, 0x16)];
            }
            for (i = 0; i < 10; i++) {
                if (w->act[i].active != 0 && idx == w->act[i].target) {
                    switch (w->act[i].id) {
                        case 0x855:
                        case 0x859:
                        case 0x85A:
                        case 0x862:
                        case 0x863:
                        case 0x864:
                        case 0x865:
                        case 0x867:
                        case 0x868:
                        case 0x86C:
                        case 0x86D:
                        case 0x870:
                        case 0x871:
                        case 0x877:
                        case 0x87B:
                        case 0x87C:
                        case 0x87E:
                        case 0x881:
                        case 0x882:
                        case 0x883:
                        case 0x884:
                        case 0x886:
                        case 0x887:
                        case 0x88B:
                        case 0x88C:
                        case 0x88F:
                        case 0x890:
                        case 0x895:
                        case 0x89C:
                        case 0x89F:
                        case 0x8A0:
                        case 0x8A1:
                        case 0x8A2:
                        case 0x8A4:
                        case 0x8A5:
                        case 0x8A9:
                        case 0x8AA:
                        case 0x8AD:
                        case 0x8AE:
                        case 0x8B5:
                        case 0x8B6:
                        case 0x8B7:
                        case 0x8B8:
                        case 0x8BD:
                        case 0x8BE:
                        case 0x8BF:
                        case 0x8C0:
                        case 0x8C2:
                        case 0x8C3:
                        case 0x8C7:
                        case 0x8C8:
                        case 0x8D2:
                        case 0x8D7:
                        case 0x8DF:
                        case 0x8E0:
                        case 0x8E1:
                        case 0x8E2:
                        case 0x8E4:
                        case 0x8E5:
                        case 0x8E9:
                        case 0x8EA:
                        case 0xA19:
                            found = 1;
                            goto done1;
                    }
                }
            }
            found = 0;
        done1:
            if (found) {
                ok = 0;
                continue;
            }
            for (i = 0; i < 10; i++) {
                if (w->act[i].active != 0 && id2 == w->act[i].id) {
                    found = 1;
                    goto done2;
                }
            }
            found = 0;
        done2:
            if (found) {
                ok = 0;
                continue;
            }
            switch (id2) {
                case 0x858:
                case 0x87A:
                case 0x8D5: {
                    s32 j;
                    Room *r = data_0213e238;
                    ok      = 0;
                    for (j = 0; j < 5; r++, j++) {
                        if (r->flags & 1) {
                            ok = 1;
                            break;
                        }
                    }
                    break;
                }
                case 0x857:
                case 0x879:
                case 0x8D4:
                    if (*(s32 *) (data_0213d290 + 0xA4) != -1 &&
                        func_0204e1cc(data_0213d348, 2, *(s32 *) (data_0213d290 + 0xA4), 0) == 0 &&
                        func_0204e1cc(data_0213d348, 2, *(s32 *) (data_0213d290 + 0xA4), 1) == 0 &&
                        func_0204e1cc(data_0213d348, 2, *(s32 *) (data_0213d290 + 0xA4), 2) == 0) {
                        ok = 0;
                    }
                    break;
                case 0x859:
                    if (!(*(u32 *) data_0213df5c & 8) || data_0213e0a8->unk_F4 == 9) {
                        ok = 0;
                    }
                    break;
                case 0x863:
                case 0x882:
                case 0x8A0:
                case 0x8BE:
                case 0x8E0:
                    if (w->unk_984 != 3) {
                        ok = 0;
                    }
                    break;
                case 0x865:
                case 0x884:
                case 0x8A2:
                case 0x8C0:
                case 0x8E2:
                    if (func_0207354c(data_0213df5c + 0x4200, 0x10) == 0 && func_0207354c(data_0213df5c + 0x4200, 0x1A) == 0) {
                        ok = 0;
                    }
                    break;
            }
        }
        if (ok == 0) {
            return;
        }
        func_020787ac(w, (u8) w->ent[idx].unk_18, id2, type2);
    } else if (w->ent[idx].state == 0) {
        if (func_020733e0(data_0213df5c + 0x4200) >= data_02132404[idx * 0x14]) {
            return;
        }
        id = func_0204cbc0(0x901, 0x905);
        e  = &w->ent[(u32) idx];
        func_020787ac(w, (u8) e->unk_18, id, e->type);
    }
}
