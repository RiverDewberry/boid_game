#ifndef UI_UTILS_H
#define UI_UTILS_H

#include <raylib.h>

Camera2D TargetScreenSpace(float width, float height);

char IsMouseOverBox(Camera2D cam, Rectangle box);
void DrawTextBox(Rectangle box, char * text, float fontSize, Color backgroundColor, Color textColor);

#endif
