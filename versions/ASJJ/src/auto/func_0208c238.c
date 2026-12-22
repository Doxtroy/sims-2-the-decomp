/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Factory: allocates the object for a type id and returns its interface pointer. */

typedef struct List {
    void *vtbl;
    s32 unk_04;
    s32 count;
    s32 pos;
    u8 buf[4];
    s32 unk_14;
    s32 unk_18;
    u8 unk_1C;
} List;

typedef struct Item {
    void *vtbl;
    s32 id;
    s32 unk_08;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
} Item;

typedef struct Combo {
    List list;
    Item item;
    s32 unk_30;
} Combo;

void *func_020468a0(s32 size, s32 heap, s32 align);
s16 *func_0208aebc(s32 id);
void *func_02090f68(void *obj, s32 owner, s32 id, s32 flag);
void *func_02096ce0(void *obj, s32 owner, s32 id);
void *func_02092850(void *obj, s32 owner, s32 id);
void *func_0208e45c(void *obj, s32 owner, s32 id);
void *func_0209436c(void *obj, s32 owner, s32 id);
void *func_02090ce4(void *obj, s32 owner, s32 id);
void *func_0208f4a8(void *obj, s32 owner, s32 id);
void *func_0208f110(void *obj, s32 owner, s32 id);
void *func_0209abf4(void *obj, s32 owner, s32 id);
void *func_02090bec(void *obj, s32 owner, s32 id);
void *func_0209491c(void *obj, s32 owner, s32 id);
void *func_02094d48(void *obj, s32 owner, s32 id);
void *func_020990c0(void *obj, s32 owner);
void *func_02099e74(void *obj, s32 owner, s32 id);
void *func_0208e014(void *obj, s32 owner, s32 id);
void *func_02099334(void *obj, s32 owner, s32 id);
void *func_02098b3c(void *obj, s32 owner, s32 id);
void *func_02099880(void *obj, s32 owner, s32 id);
void *func_02096d74(void *obj, s32 owner, s32 id);
void *func_0208f834(void *obj, s32 owner, s32 id);
void *func_02099af4(void *obj, s32 owner, s32 id);
void *func_020936bc(void *obj);
extern u8 data_0212f864[];
extern u8 data_0212f88c[];
extern u8 data_0212f8f8[];
extern u8 data_02133048[];
extern u8 data_021330ec[];
extern u8 data_02133104[];
extern u8 data_02133144[];
extern u8 data_02133180[];
extern u8 data_021331bc[];
extern u8 data_021331e4[];
extern u8 data_02133a18[];

void *func_0208c238(u32 arg0, s32 arg1) {
    void *obj;
    u8 *p;
    u8 *t;
    s32 i;
    s32 v;

    obj = NULL;
    switch (arg0) {
        case 0x3:
            obj = func_020468a0(0x30, 0, 4);
            if (obj != NULL) {
                ((List *) obj)->vtbl   = data_02133048;
                ((List *) obj)->unk_04 = arg1;
                ((List *) obj)->count  = 0;
                ((List *) obj)->pos    = 0;
                ((List *) obj)->unk_14 = 0;
                ((List *) obj)->unk_1C = 1;
                ((List *) obj)->vtbl   = data_0212f8f8;
                p                      = obj;
                i                      = ((List *) obj)->count;
                if (i > ((List *) obj)->pos) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                    } while (i > ((List *) obj)->pos);
                }
                t                            = p + ((List *) p)->pos;
                t[0x10]                      = 1;
                ((List *) obj)->pos          = ((List *) obj)->pos + 1;
                ((List *) obj)->count        = ((List *) obj)->count + 1;
                ((Combo *) obj)->item.vtbl   = data_021330ec;
                ((Combo *) obj)->item.id     = 3;
                ((Combo *) obj)->item.unk_08 = func_0208aebc(3)[7];
                ((Combo *) obj)->item.unk_0C = 1;
                ((Combo *) obj)->item.unk_0D = 0;
                ((Combo *) obj)->list.vtbl   = data_0212f864;
                ((Combo *) obj)->item.vtbl   = data_0212f88c;
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x20;
            }
            break;
        case 0x16:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02090f68(obj, arg1, arg0, 1);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x22:
            obj = func_020468a0(0x10, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = 0x22;
                ((Item *) obj)->unk_08 = func_0208aebc(0x22)[7];
                ((Item *) obj)->unk_0C = 0;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133104;
            }
            break;
        case 0x52:
            obj = func_020468a0(0x10, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = 0x52;
                ((Item *) obj)->unk_08 = func_0208aebc(0x52)[7];
                ((Item *) obj)->unk_0C = 0;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133144;
            }
            break;
        case 0x132:
        case 0x133:
        case 0x135:
        case 0x136:
        case 0x137:
        case 0x138:
        case 0x139:
        case 0x13A:
        case 0x13B:
        case 0x13D:
        case 0x13E:
            obj = func_020468a0(0x14, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = arg0;
                ((Item *) obj)->unk_08 = func_0208aebc(arg0)[7];
                ((Item *) obj)->unk_0C = 1;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133a18;
                ((Item *) obj)->unk_0E = 1;
            }
            break;
        case 0x134:
        case 0x13C:
        case 0x13F:
        case 0x140:
        case 0x141:
        case 0x142:
        case 0x143:
        case 0x144:
        case 0x145:
        case 0x146:
        case 0x147:
        case 0x148:
            obj = func_020468a0(0x14, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = arg0;
                ((Item *) obj)->unk_08 = func_0208aebc(arg0)[7];
                ((Item *) obj)->unk_0C = 1;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133a18;
                ((Item *) obj)->unk_0E = 0;
            }
            break;
        case 0x12C:
        case 0x12D:
        case 0x12E:
        case 0x12F:
        case 0x130:
        case 0x131:
            obj = func_020468a0(0x10, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = arg0;
                ((Item *) obj)->unk_08 = func_0208aebc(arg0)[7];
                ((Item *) obj)->unk_0C = 0;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133180;
            }
            break;
        case 0x26:
        case 0x27:
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
            obj = func_020468a0(0x10, 0, 4);
            if (obj != NULL) {
                ((Item *) obj)->vtbl   = data_021330ec;
                ((Item *) obj)->id     = arg0;
                ((Item *) obj)->unk_08 = func_0208aebc(arg0)[7];
                ((Item *) obj)->unk_0C = 0;
                ((Item *) obj)->unk_0D = 0;
                ((Item *) obj)->vtbl   = data_02133180;
            }
            break;
        case 0x24:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02096ce0(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x51:
            obj = func_020468a0(0x10, 0, 4);
            if (obj != NULL) {
                obj = func_020936bc(obj);
            }
            break;
        case 0x53:
        case 0x54:
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x58:
        case 0x59:
        case 0x5A:
        case 0x5B:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02092850(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x79:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x7E:
        case 0x7F:
            obj = func_020468a0(0x64, 0, 4);
            if (obj != NULL) {
                obj = func_0208e45c(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8A:
        case 0x8B:
        case 0x8C:
        case 0x8D:
        case 0x8E:
        case 0x8F:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0209436c(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x96:
        case 0x97:
        case 0x98:
        case 0x99:
        case 0x9A:
        case 0x9B:
        case 0x9C:
        case 0x9D:
        case 0x9E:
        case 0x9F:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02090ce4(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x5C:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02090f68(obj, arg1, arg0, 0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB1:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0208f4a8(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x5D:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0208f110(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x5E:
        case 0xA0:
        case 0xA2:
        case 0xA3:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02090f68(obj, arg1, arg0, 1);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x69:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0209abf4(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB2:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02090bec(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB3:
        case 0xB6:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0209491c(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xA1:
            obj = func_020468a0(0x30, 0, 4);
            if (obj != NULL) {
                obj = func_02094d48(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x20;
            }
            break;
        case 0xB4:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_020990c0(obj, arg1);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB7:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02099e74(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
        case 0xAC:
        case 0xAD:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_0208e014(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB5:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02099334(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xB9:
        case 0xBA:
        case 0xBB:
        case 0xBC:
        case 0xBD:
        case 0xBE:
        case 0xBF:
        case 0xC0:
        case 0xC1:
        case 0xC2:
        case 0xC3:
        case 0xC4:
        case 0xC5:
        case 0xC6:
        case 0xC7:
        case 0xC8:
        case 0xC9:
        case 0xCA:
        case 0xCB:
        case 0xCC:
        case 0xCD:
        case 0xCE:
        case 0xCF:
        case 0xD0:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02098b3c(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xD1:
        case 0xD2:
        case 0xD3:
        case 0xD4:
        case 0xD5:
        case 0xD6:
        case 0xD7:
        case 0xD8:
        case 0xD9:
        case 0xDA:
        case 0xDB:
        case 0xDC:
        case 0xDD:
        case 0xDE:
        case 0xDF:
        case 0xE0:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE4:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0xE8:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02099880(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0xE9:
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xF0:
        case 0xF1:
        case 0xF2:
        case 0xF3:
        case 0xF4:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02096d74(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
        case 0x94:
            obj = func_020468a0(0x34, 0, 4);
            if (obj != NULL) {
                ((List *) obj)->vtbl         = data_02133048;
                ((List *) obj)->unk_04       = arg1;
                ((List *) obj)->count        = 0;
                ((List *) obj)->pos          = 0;
                ((List *) obj)->unk_14       = 0;
                ((List *) obj)->unk_1C       = 1;
                ((Combo *) obj)->item.vtbl   = data_021330ec;
                ((Combo *) obj)->item.id     = arg0;
                ((Combo *) obj)->item.unk_08 = func_0208aebc(arg0)[7];
                ((Combo *) obj)->item.unk_0C = 0;
                ((Combo *) obj)->item.unk_0D = 1;
                ((Combo *) obj)->list.vtbl   = data_021331bc;
                ((Combo *) obj)->item.vtbl   = data_021331e4;
                ((Combo *) obj)->unk_30      = 0;
                p                            = obj;
                i                            = ((List *) obj)->count;
                v                            = ((List *) obj)->pos;
                if (i > v) {
                    do {
                        t = p + (i - 1);
                        v = t[0x10];
                        t = p + i;
                        i -= 1;
                        t[0x10] = v;
                        v       = ((List *) obj)->pos;
                    } while (i > v);
                }
                t                     = p + v;
                t[0x10]               = 9;
                ((List *) obj)->pos   = ((List *) obj)->pos + 1;
                ((List *) obj)->count = ((List *) obj)->count + 1;
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x20;
            }
            break;
        case 0xFD:
            obj = func_020468a0(0x30, 0, 4);
            if (obj != NULL) {
                obj = func_0208f834(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x20;
            }
            break;
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
            obj = func_020468a0(0x5C, 0, 4);
            if (obj != NULL) {
                obj = func_02099af4(obj, arg1, arg0);
            }
            if (obj != NULL) {
                obj = (u8 *) obj + 0x4C;
            }
            break;
        default:
            break;
    }
    ((Item *) obj)->id = arg0;
    return obj;
}
