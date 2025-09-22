/* Copyright (c) 2025 csode
 * Licensed under the GPL3 License. See LICENSE file for details.
 */

 /* \
===================================WARNING========================================================================================
=                                                                                                                                =
=  I do not do any error checking so everything you provide should be valid. I am aware people with out prior knowledge will not =
=  be able to use it. So it might segfault if you provide the wrong information                                                  =
=                                                                                                                                =
==================================================================================================================================
*/

// Complete Example
#if 0
#include "quickui.h"
#include "raylib.h"

void raylib_draw_rect(qui_Context *ctx, float x, float y, float w, float h, qui_Color col) {
    DrawRectangle((int)x, (int)y, (int)w, (int)h, (Color){col.r, col.g, col.b, col.a});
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

int main() {
    InitWindow(800, 600, "QUICK-UI Demo");
    
    qui_Context ui;
    qui_init(&ui, NULL);
    ui.draw_rect = raylib_draw_rect;
    ui.draw_text = raylib_draw_text;
    ui.text_width = raylib_text_width;
    ui.text_height = raylib_text_height;
    
    int checkbox_val = 0;
    float slider_val = 50.0f;
    
    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            qui_mouse_down(&ui, GetMouseX(), GetMouseY());
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            qui_mouse_up(&ui, GetMouseX(), GetMouseY());
        qui_mouse_move(&ui, GetMouseX(), GetMouseY());
        
        BeginDrawing();
        ClearBackground(DARKGRAY);
        
        qui_begin(&ui, 20, 20);
        qui_button(&ui, "Hello World!");
        qui_checkbox(&ui, "Enable Feature", &checkbox_val);
        qui_slider_float(&ui, "Value", &slider_val, 0.0f, 100.0f, 200.0f);
        qui_end(&ui);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}

#endif

#ifndef QUICK_UI_H
#define QUICK_UI_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef uint32_t qui_Id;

typedef struct {
    int x;
    int y;
} qui_Vec2;

typedef struct {
    int r;
    int g;
    int b;
    int a;
} qui_Color;

// Image information
typedef struct {
    void *data;
    int width;
    int height;
    int channels;
} qui_Image;

// Rectangle information
typedef struct {
    int width;
    int height;
    int pos_x;
    int pos_y;
} qui_Rect;

typedef struct qui_Context {
    int width;
    int height;
    const char *text;
    bool is_running;

    qui_Id active_id;
    qui_Id hot_id;
    qui_Id keyboard_focus_id;

    qui_Vec2 mouse_pos;

    qui_Color col_box;
    qui_Color col_box_hot;
    qui_Color col_box_active;
    qui_Color col_text;

    bool popup_open;
    qui_Vec2 popup_pos;
    qui_Vec2 popup_size;

    int mouse_down;
    int mouse_pressed;
    int mouse_released;

    int key_pressed;
    int key_backspace;
    int key_enter;

    // Drag support
    float drag_offset_x;
    float drag_offset_y;

    qui_Id last_id;
    float cursor_x;
    float cursor_y;
    float spacing_x;
    float spacing_y;
    
    void *font;
    float font_size;
    float font_spacing;

    float layout_offset_x;
    float layout_offset_y;
    float saved_cursor_x;
    float saved_cursor_y;
    float saved_offset_x;
    float saved_offset_y;

    void *userdata;

    
    void (*draw_rect)(struct qui_Context*, float x, float y, float w, float h, qui_Color col);
    void (*draw_text)(struct qui_Context*, const char *text, float x, float y);
    float (*text_width)(struct qui_Context*, const char *text);
    float (*text_height)(struct qui_Context*, const char *text);
    void (*draw_image)(struct qui_Context*, qui_Image *img, float x, float y, float w, float h);
} qui_Context;


void qui_init(qui_Context *qui_ctx, void *user_data); // This is used to Initalize the context with default values
void qui_begin(qui_Context *qui_ctx, float start_x, float start_y); // Begin The context
void qui_end(qui_Context *qui_ctx); // End the context
void qui_set_font(qui_Context *qui_ctx, void *font, float font_size, float font_spacing); // Font setting function

bool qui_begin_window(qui_Context *ctx, const char *title, qui_Vec2 size, qui_Vec2 *pos); // Begin window function returns true on success 
void qui_end_window(qui_Context *ctx);

void qui_mouse_down(qui_Context *ctx, int x, int y);       
void qui_mouse_up(qui_Context *ctx, int x, int y);
void qui_mouse_move(qui_Context *ctx, int x, int y);
void qui_feed_mouse_button(qui_Context *ctx, int pressed);
void qui_feed_key_backspace(qui_Context *ctx);
void qui_feed_key_enter(qui_Context *ctx);

qui_Vec2 qui_vec2(int x, int y); // Creating  qui_Vector2 returns a qui_Vector2
qui_Rect qui_rec(int width, int height, int pos_x, int pos_y);

void qui_draw_rect(qui_Context *ctx, qui_Rect *rec, qui_Color col);
void qui_draw_text(qui_Context *ctx, const char *text, float x, float y);

// All of the functions here will return 1 on success
int qui_button(qui_Context *ctx, const char *label); // You provide it the context and button text to display. returns 1 on success. 
int qui_checkbox(qui_Context *ctx, const char *label, int *value); // This will create a checkbox to manipulate the data based on the value u provide it. returns 1 on success.
int qui_slider(qui_Context *ctx, const char *label, float *value, float minv, float maxv, float width); // This will create a slider. Will return 1 on success and this will be used to manipulate the value u provide it.
int qui_textbox(qui_Context *ctx, char *buffer, size_t cap, float width);// You can create the text box that is needed

// Button additionality with images 

void qui_draw_image(qui_Context *ctx, qui_Image *image, float x, float y, float w, float h); 
int qui_image_button(qui_Context *ctx, qui_Image *image, float button_width, float button_height, float img_width, float img_height);
int qui_image_button_with_label(qui_Context *ctx, qui_Image *image, const char *label, float img_width, float img_height);
int qui_image_button_vertical(qui_Context *ctx, qui_Image *image, const char *label, float img_width, float img_height); 

#endif // QUICK_UI_H
