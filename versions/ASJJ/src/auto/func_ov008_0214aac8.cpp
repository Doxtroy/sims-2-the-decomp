/* compiler: 1.2/sp2p3 */
/* thunkobj: func_ov008_0214aac8 -> func_ov008_02149f48 */
/* func_ov008_0214aac8: this-adjusting thunk (this -= 36) of the override func_ov008_02149f48 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_ov008_02149f48(void);

struct ThunkB0_ov008_0214afa8 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_ov008_0214afa8 {
    virtual void Target();
};
struct Thunk_ov008_0214afa8 : ThunkB0_ov008_0214afa8, ThunkB1_ov008_0214afa8 {
    virtual void Key();
    void Target();
};

void Thunk_ov008_0214afa8::Key() {}
