/* compiler: 1.2/sp2p3 */
/* thunkobj: func_ov008_0214af98 -> func_ov008_0214a34c */
/* func_ov008_0214af98: this-adjusting thunk (this -= 36) of the override func_ov008_0214a34c in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_ov008_0214a34c(void);

struct ThunkB0_ov008_0214af98 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_ov008_0214af98 {
    virtual void Target();
};
struct Thunk_ov008_0214af98 : ThunkB0_ov008_0214af98, ThunkB1_ov008_0214af98 {
    virtual void Key();
    void Target();
};

void Thunk_ov008_0214af98::Key() {}
