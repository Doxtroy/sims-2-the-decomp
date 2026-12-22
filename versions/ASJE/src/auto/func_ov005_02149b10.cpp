/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct BgCnt {
    u16 v;
};

struct Item {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void SetState(s32 s);
    u8 pad[0x8c - 4];
    u8 pressed;
    u8 b8d;
    u8 b8e;
};

struct Menu {
    u8 pad0[0x24];
    Item **items;
    u32 top;
    u8 ids[0x40];
    u32 total;
    u32 sel;
    u32 count;
};

struct Entry {
    u8 kind;
    u8 b;
    u16 val;
};

struct Pos {
    u8 x;
    u8 y;
};

struct G580 {
    u8 pad[0xf4];
    s32 f4;
};

extern "C" {
void func_020d5880(s32);
void func_02048090(s32, s32, s32, s32, s32, s32);
void func_020165bc(Item *, s32);
void func_0203cd5c(s32);
void func_02051b08(BgCnt);
void func_020519d8(s32, s32, s32);
void *func_020521e0(s32);
void func_020512c0(s32, s32, s32, void *, s32);
void func_020a7fa0(s32, s32);
void func_020d5310(s32);
extern s32 data_02139e64;
extern u8 *data_0213e2f4;
extern G580 *data_0213e440;
extern const BgCnt data_ov005_0214a980;
extern const Pos data_ov005_0214a988[];
extern Entry data_ov005_0214aa7c[];
}

static inline u8 Consume(Item *it) {
    u8 r        = it->pressed;
    it->pressed = 0;
    return r;
}

static inline void Refresh(Menu *m) {
    u32 i;
    u32 s;
    func_0203cd5c(0);
    func_02051b08(data_ov005_0214a980);
    func_020519d8(3, 0, 0);
    for (i = 0; i < m->count; i++) {
        u8 id = m->ids[m->top + i];
        void *p;
        if (data_ov005_0214aa7c[id].kind > 0x2a) {
            p = data_0213e2f4 + 0x46ac + (data_ov005_0214aa7c[id].kind - 0x2b) * 16;
        } else {
            p = func_020521e0(data_ov005_0214aa7c[id].val);
        }
        func_020512c0(i * 0x30 + 0x40, data_ov005_0214a988[i].x, data_ov005_0214a988[i].y, p, 0);
    }
    s = m->sel;
    if (s - m->top < m->count) {
        m->items[s - m->top]->b8e = 1;
        m->items[s - m->top]->b8d = 1;
        func_020165bc(m->items[s - m->top], 4);
    }
}

static inline void Deselect(Menu *m) {
    u32 s = m->sel;
    if (s - m->top < m->count) {
        m->items[s - m->top]->b8e = 0;
        m->items[s - m->top]->b8d = 0;
        func_020165bc(m->items[s - m->top], 0);
    }
}

extern "C" void func_ov005_02149b10(Menu *m) {
    u32 i;
    if (Consume(m->items[7])) {
        func_020d5880(0x16c);
        func_02048090(data_02139e64, 0xc, 1, 0, 0, 0);
        return;
    }
    if (Consume(m->items[5])) {
        func_020d5880(0x16c);
        if (m->top != 0) {
            Deselect(m);
            m->top--;
            Refresh(m);
        }
        return;
    }
    if (Consume(m->items[6])) {
        func_020d5880(0x16c);
        if (m->top < m->total - m->count) {
            Deselect(m);
            m->top++;
            Refresh(m);
        }
        return;
    }
    for (i = 0; i < m->count; i++) {
        if (Consume(m->items[i]) && m->sel != m->top + i) {
            u8 id;
            func_020d5880(0x16c);
            if (m->sel != 0xff && m->sel >= m->top && m->sel - m->top < m->count) {
                m->items[m->sel - m->top]->b8e = 0;
                m->items[m->sel - m->top]->SetState(0);
            }
            m->sel = m->top + i;
            id     = m->ids[m->sel];
            {
                Entry *e                                  = &data_ov005_0214aa7c[id];
                data_0213e2f4[data_0213e440->f4 + 0x449c] = e->kind;
                if (e->kind > 0x2a) {
                    func_020a7fa0(e->kind - 0x2b, 0);
                } else {
                    func_020d5310(e->kind);
                }
            }
        }
    }
}
