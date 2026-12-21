/* compiler: 1.2/sp2p3 */
/* thunkobj: func_0209aa2c -> func_0209a1a0 */
/* func_0209aa2c: this-adjusting thunk (this -= 76) of the override func_0209a1a0 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0209a1a0(void);

struct ThunkB0_main_0209aa2c {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_0209aa2c {
    virtual void Target();
};
struct Thunk_main_0209aa2c : ThunkB0_main_0209aa2c, ThunkB1_main_0209aa2c {
    virtual void Key();
    void Target();
};

void Thunk_main_0209aa2c::Key() {}
