/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02014e3c -> func_02014d90 */
/* func_02014e3c: this-adjusting thunk (this -= 32) of the override func_02014d90 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02014d90(void);

struct ThunkB0_main_02014e3c {
    virtual void Base0Key();
    char pad[28];
};
struct ThunkB1_main_02014e3c {
    virtual void Target();
};
struct Thunk_main_02014e3c : ThunkB0_main_02014e3c, ThunkB1_main_02014e3c {
    virtual void Key();
    void Target();
};

void Thunk_main_02014e3c::Key() {}
