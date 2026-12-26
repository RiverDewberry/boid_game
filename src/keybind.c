#include "keybind.h"
#include "improvedGetKeyName.h"

#include <raylib.h>

Keybind KeybindInit(int key)
{
    return (Keybind) {
        .key = key,
        .keyinfo = 0
    };
}

char KeybindRebind(Keybind * bind)
{
    int key = GetKeyPressed();

    if (key != 0)
    {
        bind->key = key;
        return 1;
    }

    return 0;
}

const char * KebindGetBindName(Keybind * bind)
{
    return GetKeyString(bind->key);
}

void KeybindPoll(Keybind * bind)
{
    char down = IsKeyDown(bind->key);
    char up = IsKeyUp(bind->key);
    char pressed = IsKeyPressed(bind->key);
    char released = IsKeyReleased(bind->key);

    bind->keyinfo |= (released << 3) | (pressed << 2) | (down << 1) | up;
}

char KeybindGet(Keybind * bind)
{
    char info = bind->keyinfo;
    return info;
}

void KeybindReset(Keybind * bind)
{
    bind->keyinfo = 0;
}
