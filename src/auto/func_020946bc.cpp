/* compiler: 1.2/sp2p3 */
/* thunkobj: func_020946bc -> func_02094294 */
/* func_020946bc: this-adjusting thunk (this -= 76) of the override func_02094294 in the vtable of the
   second base, emitted by mwcc with the vtable (TU of the key function). The override itself is matched in its
   own file: it stays external here. Build step: thunkgen.thunkobj (keep the thunk, rename it). */
extern "C" void func_02094294(void);

struct ThunkB0_main_020946bc {
    virtual void Base0Key();
    char pad[72];
};
struct ThunkB1_main_020946bc {
    virtual void Target();
};
struct Thunk_main_020946bc : ThunkB0_main_020946bc, ThunkB1_main_020946bc {
    virtual void Key();
    void Target();
};

void Thunk_main_020946bc::Key() {}
