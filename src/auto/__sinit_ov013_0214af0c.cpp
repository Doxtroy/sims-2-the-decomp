/* compiler: 1.2/sp2p3 */
struct Fx32 {
    int v;
    Fx32() {}
    Fx32(int x) :
        v(x) {}
};

struct V2 {
    Fx32 x, y;
    V2(int a, int b) {
        x.v = a;
        y.v = b;
    }
};

struct Item {
    int a;
    Fx32 x;
    Fx32 y;
    int b;
    void SetY(Fx32 t) {
        y = t;
    }
    void Set(const V2 &v) {
        x = v.x;
        SetY(v.y);
    }
};

extern "C" {
extern Item data_ov013_0214b004[3];

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_ov013_0214af0c(void) {
    data_ov013_0214b004[0].Set(V2(0xE8000, 0xA9000));
    data_ov013_0214b004[1].Set(V2(0xE6000, 0xA7000));
    data_ov013_0214b004[2].Set(V2(0xE6000, 0xA7000));
}
}
