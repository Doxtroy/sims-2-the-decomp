/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

struct Data {
    u32 x0;
    char name[12];
    u8 rest[0xb0];
};

struct Entry {
    Data d;
    s32 timer;
};

class Alloc {};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Alloc get_alloc() const {
        return Alloc();
    }

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    void erase(u32 first, u32 last) {
        Alloc a = get_alloc();
        (void) a;
        count -= last - first;
    }

    void clear() {
        erase(0, count);
    }
};

extern "C" {
void func_020c8cec(const char *fmt, ...);
s32 func_02105be4(void (*cb)(void *));
void func_020fbf10(s32);
void func_020c8350(void *);
void func_020c8af0(void);

extern EntryVec data_021401c4;
extern s32 data_0214019c;
extern volatile s32 data_02140190;
extern s32 data_021401ac;
extern s32 data_02140184;
extern char data_02136078[];
extern char data_02135280[];
extern char data_0213605c[];
extern char data_02136048[];
extern char data_0213602c[];
extern char *data_02135b84[];
extern char data_02135c6c[];
extern char data_02135c74[];
extern char *data_02135bac[23];
extern char data_02135244[];

static inline void ChangeState(s32 s) {
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = s;
    func_020c8cec(data_02135c74, data_02135b84[data_0214019c]);
}

s32 func_020c8164(void) {
    s32 r;
    s32 n;

    data_021401c4.clear();
    data_0214019c = 0;
    data_021401ac = 0;
    func_020c8cec(data_02136078, data_02135280, data_0214019c);
    data_02140190 = 0x1c;
    data_021401ac = 0;
    r             = func_02105be4(func_020c8350);
    if (r != 2) {
        func_020c8af0();
        func_020c8cec(data_0213605c);
        func_020c8cec(data_02136048, data_02135280,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        ChangeState(9);
        return 0;
    }
    n = data_02140184;
    while (data_02140190 != 0x1d && data_021401ac == 0 && n > 0) {
        func_020fbf10(0x101d0);
        data_02140190;
        n--;
    }
    if (data_021401ac == 0) {
        ChangeState(3);
        return 1;
    }
    func_020c8cec(data_0213602c);
    return 0;
}
}
