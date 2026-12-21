/* compiler: 1.2/sp2p3 */
/* thunkobj: func_02090f90 -> func_02090ef8 */
/* func_02090f90: this-adjusting thunk (this -= 76) of the override func_02090ef8 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02090ef8(void);

struct ThunkB0_main_02090f90 {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_02090f90 {
    virtual void Target();
};
struct Thunk_main_02090f90 : ThunkB0_main_02090f90, ThunkB1_main_02090f90 {
    virtual void Key();
    void Target();
};

void Thunk_main_02090f90::Key() {}
