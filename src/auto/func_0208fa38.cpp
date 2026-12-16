/* compiler: 1.2/sp2p3 */
/* thunkobj: func_0208fa38 -> func_0208f6f8 */
/* func_0208fa38: this-adjusting thunk (this -= 32) of the override func_0208f6f8 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_0208f6f8(void);

struct ThunkB0_main_0208fa38 {
    virtual void Base0Key();
    char pad[28];
};
struct ThunkB1_main_0208fa38 {
    virtual void Target();
};
struct Thunk_main_0208fa38 : ThunkB0_main_0208fa38, ThunkB1_main_0208fa38 {
    virtual void Key();
    void Target();
};

void Thunk_main_0208fa38::Key() {}
