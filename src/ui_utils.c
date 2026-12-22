#include "ui_utils.h"

#include <math.h>
#include <raylib.h>

Camera2D TargetScreenSpace(float width, float height)
{
    Camera2D retval;

    float scale = fminf(
            GetScreenWidth()/width,
            GetScreenHeight()/height
            );

    retval.offset = (Vector2) {
            .x = 0.5 * (GetScreenWidth() - scale * width),
            .y = 0.5 * (GetScreenHeight() - scale * height),
    };

    retval.rotation = 0.0f;
    retval.target.x = 0.0f;
    retval.target.y = 0.0f;
    retval.zoom = scale;

    return retval;
}

char IsMouseOverBox(Camera2D cam, Rectangle box)
{
    Vector2 mousePos = GetMousePosition();
    mousePos = GetScreenToWorld2D(mousePos, cam);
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
