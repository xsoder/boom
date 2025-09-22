#include "raylib.h"
#include "quickui.h"

#define WIDTH  1200
#define HEIGHT 720

struct customColor {
    float hue;
    float sat;
    float val;
};

Color BG = CLITERAL(Color) { 0x16, 0x16, 0x16, 0x00 };

void raylib_draw_rect(struct qui_Context*, float x, float y, float w, float h, qui_Color col)  {
    DrawRectangle((int)x, (int)y, (int)w, (int)h, (Color) {col.r, col.g, col.b, col.a});
}

void raylib_draw_text(qui_Context *ctx, const char *text, float x, float y) {
    DrawText(text, (int)x, (int)y, 20, WHITE);
}

float raylib_text_width(qui_Context *ctx, const char *text) {
    return (float)MeasureText(text, 20);
}

float raylib_text_height(qui_Context *ctx, const char *text) {
    return 20.0f;
}

int main(void)
{
    static int startPosX = 0;
    static int startPosY = 0;
    static int endPosX   = 0;
    static int endPosY   = 0;
    static float thick   = 0;

    InitWindow(WIDTH, HEIGHT, "Boom");

    struct customColor canvas = {
        .hue = 0.0f,
        .sat = 0.0f,
        .val = 1.0f,
    };

    struct customColor figure = {
        .hue = 0.0f,
        .sat = 0.0f,
        .val = 1.0f,
    };

    qui_Context ctx = {0}; 
    qui_init(&ctx, NULL);
    ctx.draw_rect = raylib_draw_rect;
    ctx.draw_text = raylib_draw_text;
    SetTargetFPS(60);
    while(!WindowShouldClose()) {
        Vector2 mouse_pos = GetMousePosition();
        qui_mouse_move(&ctx, (int)mouse_pos.x, (int)mouse_pos.y);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            qui_mouse_down(&ctx, (int)mouse_pos.x, (int)mouse_pos.y);
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            qui_mouse_up(&ctx, (int)mouse_pos.x, (int)mouse_pos.y);
        }

        BeginDrawing();
        ClearBackground(BG);

        qui_begin(&ctx, 10.0, 10.0);
        qui_Vec2 size = {400 , GetScreenHeight()};
        qui_Vec2 pos = {GetScreenWidth() - size.x , 0};


        Vector2 canvasSize = { 700, 500 };
        int posX = GetScreenWidth() - canvasSize.x - canvasSize.x/2 - pos.x/8;
        int posY = GetScreenHeight()/8;
        Vector2 menuBar = { 0, 0 };
        DrawRectangle(menuBar.x, menuBar.y, GetScreenWidth(), 40, CLITERAL(Color){0x56, 0x56, 0x56, 0xFF});
        DrawRectangle(posX, posY, canvasSize.x, canvasSize.y, ColorFromHSV(canvas.hue, canvas.sat, canvas.val));

        if (qui_button(&ctx, "File")) {
            qui_Vec2 menuSize = {50 , 10};
            qui_Vec2 menuBarWin = { menuBar.x + raylib_text_width(&ctx, "File"), menuBar.y + raylib_text_height(&ctx, "File") };
            if (qui_begin_window(&ctx, "Menu", menuSize, &menuBarWin)) {
                if(qui_button(&ctx, "Export")){
                    return 0;
                }
                qui_end_window(&ctx);
            }
        }


        if (qui_begin_window(&ctx, "Menu", size, &pos)) {
            qui_slider(&ctx, "Hue: ", &canvas.hue, 0, 360, (float)size.x - 150.0f);
            ctx.cursor_y += 15.0f;

            qui_slider(&ctx, "C.Sat: ", &canvas.sat, 0, 1,   (float)size.x - 150.0f);
            ctx.cursor_y += 15.0f;
            
            qui_slider(&ctx, "C.Val: ", &canvas.val, 0, 1,   (float)size.x - 150.0f);
            ctx.cursor_y += 50.0f;

            qui_slider(&ctx, "F.Hue: ", &figure.hue, 0, 360, (float)size.x - 150.0f);
            ctx.cursor_y += 15.0f;

            qui_slider(&ctx, "F.Sat: ", &figure.sat, 0, 1,   (float)size.x - 150.0f);
            ctx.cursor_y += 15.0f;

            qui_slider(&ctx, "F.Val: ", &figure.val, 0, 1,   (float)size.x - 150.0f);
            ctx.cursor_y += 50.0f;

            qui_slider(&ctx, "F.Val: ", &thick,      0, 100.0f,   (float)size.x - 150.0f);
            ctx.cursor_y += 50.0f;

            qui_end_window(&ctx);
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if (mouse_pos.x < canvasSize.x && mouse_pos.y < canvasSize.y) {
                startPosX = mouse_pos.x;
                startPosY = mouse_pos.y;
            }
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            if (mouse_pos.x < canvasSize.x && mouse_pos.y < canvasSize.y) {
                endPosX = mouse_pos.x;
                endPosY = mouse_pos.y;
            }
        }
        Vector2 lineStart = {startPosX, startPosY};
        Vector2 lineEnd =   {endPosX, endPosY};
        DrawLineEx(lineStart, lineEnd, thick, ColorFromHSV(figure.hue, figure.sat, figure.val));
        qui_end(&ctx);
        EndDrawing();
    }
    CloseWindow();
}
