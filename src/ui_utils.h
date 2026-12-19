#ifndef UI_UTILS_H
#define UI_UTILS_H

#include <raylib.h>

char IsMouseOverBox(Rectangle box);
void DrawTextBox(Rectangle box, char * text, float fontSize, Color backgroundColor, Color textColor);

#endif
