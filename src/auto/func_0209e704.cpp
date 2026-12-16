/* compiler: 1.2/sp2p3 */
/* thunkobj: func_0209e704 -> func_0209cc28 */
/* func_0209e704: this-adjusting thunk (this -= 36) of the override func_0209cc28 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0209cc28(void);

struct ThunkB0_main_0209e704 {
    virtual void Base0Key();
    char pad[32];
};
struct ThunkB1_main_0209e704 {
    virtual void Target();
};
struct Thunk_main_0209e704 : ThunkB0_main_0209e704, ThunkB1_main_0209e704 {
    virtual void Key();
    void Target();
};

void Thunk_main_0209e704::Key() {}
