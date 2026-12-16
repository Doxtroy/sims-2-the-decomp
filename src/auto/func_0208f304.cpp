/* compiler: 1.2/sp2p3 */
/* thunkobj: func_0208f304 -> func_0208f108 */
/* func_0208f304: this-adjusting thunk (this -= 76) of the override func_0208f108 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0208f108(void);

struct ThunkB0_main_0208f304 {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_0208f304 {
    virtual void Target();
};
struct Thunk_main_0208f304 : ThunkB0_main_0208f304, ThunkB1_main_0208f304 {
    virtual void Key();
    void Target();
};

void Thunk_main_0208f304::Key() {}
