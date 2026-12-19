#include "ui_utils.h"

#include <raylib.h>

char IsMouseOverBox(Rectangle box)
{
    Vector2 mousePos = GetMousePosition();
    return CheckCollisionPointRec(mousePos, box);
}

void DrawTextBox(Rectangle box, char * text, float fontSize, Color backgroundColor, Color textColor)
{
    Font font = GetFontDefault();
    Vector2 textArea = MeasureTextEx(font, text, fontSize, fontSize / 10.0f);

    DrawRectangleRec(box, backgroundColor);
    DrawText(
            text,
            box.x + (box.width - textArea.x) * 0.5f,
            box.y + (box.height - textArea.y) * 0.5f,
            fontSize,
            textColor
            );
}
