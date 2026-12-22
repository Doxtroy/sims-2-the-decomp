/* compiler: 1.2/sp2p3 */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

typedef s32 M2C_UNK;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Elem {
    u8 unk_00[0x1C];
    u32 flags;
    Fx32 a_y;
    u32 unk_24;
    Fx32 b_y;
    u8 unk_2C[0x74 - 0x2C];
};

struct Slot {
    Elem e[4];
    u8 unk_1D0[8];
};

extern "C" {
extern s32 data_027e0000;
extern Slot data_021392f8[];
}

static inline Elem *GetElem(s32 cur, s32 i) {
    return &data_021392f8[cur].e[i];
}

extern "C" void func_0203c2bc(s32 i, s32 y) {
    s32 cur              = data_027e0000;
    GetElem(cur, i)->b_y = Fx32(y);
    GetElem(cur, i)->a_y = Fx32(y);
    data_021392f8[cur].e[i].flags |= 0x500;
}