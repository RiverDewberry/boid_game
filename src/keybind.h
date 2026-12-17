#ifndef KEYBIND_H
#define KEYBIND_H


#define IS_UP(k) ((k&1)!=0)
#define IS_DOWN(k) ((k&2)!=0)
#define IS_PRESSED(k) ((k&4)!=0)
#define IS_RELEASED(k) ((k&8)!=0)

typedef struct Keybind {
    int key;
    char keyinfo;
} Keybind;

Keybind KeybindInit(int key);

// attempts to rebind the keybind, returns 1 when it works
char KeybindRebind(Keybind * bind);

const char * KebindGetBindName(Keybind * bind);

// Note: if you poll multiple times between a tick, you can get a keybind that
// is up, down, pressed, and released

void KeybindPoll(Keybind * bind);

// returns info polled from the keybind since the last tick
char KeybindGet(Keybind * bind);

// clears the polled data after a tick
void KeybindReset(Keybind * bind);

#endif
