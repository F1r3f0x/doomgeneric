#include "raylib.h"
#include "doomgeneric.h"
#include "doomkeys.h"

#include <stdio.h>
#include <ctype.h>

// Doom resolution
#define DOOMGENERIC_RESX 320
#define DOOMGENERIC_RESY 200

static Texture2D texture;
static Image image;

/*
    Initialize your platfrom (create window, framebuffer, etc...).
*/
void DG_Init()
{
    // Initialize Raylib window
    InitWindow(640, 400, "Doom Generic - Raylib");
    SetTargetFPS(35); // Doom runs at 35 FPS

    // Create an image for the framebuffer
    // Doomgeneric outputs XRGB8888 (32-bit)
    image = GenImageColor(DOOMGENERIC_RESX, DOOMGENERIC_RESY, BLACK);
    image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    texture = LoadTextureFromImage(image);
}

/*
    Initialize your platfrom (create window, framebuffer, etc...).`
*/
void DG_DrawFrame()
{
    // Debug: Uncomment to verify the game loop is running
    // printf("Frame\n");

    // Fix alpha channel (set to 255) so Raylib draws it opaque
    uint32_t *pixel = (uint32_t *)DG_ScreenBuffer;
    for (int i = 0; i < DOOMGENERIC_RESX * DOOMGENERIC_RESY; i++)
    {
        pixel[i] |= 0xFF000000;
    }

    // Update the texture with the buffer from doomgeneric
    UpdateTexture(texture, DG_ScreenBuffer);

    BeginDrawing();
        ClearBackground(BLACK);
        
        // Draw the texture scaled to the window size
        DrawTexturePro(texture, 
            (Rectangle){0, 0, (float)texture.width, (float)texture.height},
            (Rectangle){0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
            (Vector2){0, 0}, 0.0f, WHITE);

    EndDrawing();
}

void DG_SleepMs(uint32_t ms)
{
    WaitTime((double)ms / 1000.0);
}

uint32_t DG_GetTicksMs()
{
    return (uint32_t)(GetTime() * 1000.0);
}

// Key mapping structure
typedef struct {
    int raylibKey;
    unsigned char doomKey;
} KeyMap;

// Map Raylib keys to Doom keys
static const KeyMap keyMap[] = {
    { KEY_RIGHT, KEY_RIGHTARROW },
    { KEY_LEFT, KEY_LEFTARROW },
    { KEY_UP, KEY_UPARROW },
    { KEY_DOWN, KEY_DOWNARROW },
    { KEY_ESCAPE, KEY_ESCAPE },
    { KEY_ENTER, KEY_ENTER },
    { KEY_TAB, KEY_TAB },
    { KEY_F1, KEY_F1 },
    { KEY_F2, KEY_F2 },
    { KEY_F3, KEY_F3 },
    { KEY_F4, KEY_F4 },
    { KEY_F5, KEY_F5 },
    { KEY_F6, KEY_F6 },
    { KEY_F7, KEY_F7 },
    { KEY_F8, KEY_F8 },
    { KEY_F9, KEY_F9 },
    { KEY_F10, KEY_F10 },
    { KEY_F11, KEY_F11 },
    { KEY_F12, KEY_F12 },
    { KEY_BACKSPACE, KEY_BACKSPACE },
    { KEY_PAUSE, KEY_PAUSE },
    { KEY_LEFT_CONTROL, KEY_RCTRL },
    { KEY_RIGHT_CONTROL, KEY_RCTRL },
    { KEY_LEFT_SHIFT, KEY_RSHIFT },
    { KEY_RIGHT_SHIFT, KEY_RSHIFT },
    { KEY_LEFT_ALT, KEY_LALT },
    { KEY_RIGHT_ALT, KEY_LALT },
    { KEY_SPACE, ' ' },
    { KEY_MINUS, '-' },
    { KEY_EQUAL, '=' },
    { KEY_LEFT_BRACKET, '[' },
    { KEY_RIGHT_BRACKET, ']' },
    { KEY_BACKSLASH, '\\' },
    { KEY_SEMICOLON, ';' },
    { KEY_APOSTROPHE, '\'' },
    { KEY_COMMA, ',' },
    { KEY_PERIOD, '.' },
    { KEY_SLASH, '/' },
    { KEY_GRAVE, '`' },
    { KEY_ZERO, '0' },
    { KEY_ONE, '1' },
    { KEY_TWO, '2' },
    { KEY_THREE, '3' },
    { KEY_FOUR, '4' },
    { KEY_FIVE, '5' },
    { KEY_SIX, '6' },
    { KEY_SEVEN, '7' },
    { KEY_EIGHT, '8' },
    { KEY_NINE, '9' },
    { KEY_A, 'a' },
    { KEY_B, 'b' },
    { KEY_C, 'c' },
    { KEY_D, 'd' },
    { KEY_E, 'e' },
    { KEY_F, 'f' },
    { KEY_G, 'g' },
    { KEY_H, 'h' },
    { KEY_I, 'i' },
    { KEY_J, 'j' },
    { KEY_K, 'k' },
    { KEY_L, 'l' },
    { KEY_M, 'm' },
    { KEY_N, 'n' },
    { KEY_O, 'o' },
    { KEY_P, 'p' },
    { KEY_Q, 'q' },
    { KEY_R, 'r' },
    { KEY_S, 's' },
    { KEY_T, 't' },
    { KEY_U, 'u' },
    { KEY_V, 'v' },
    { KEY_W, 'w' },
    { KEY_X, 'x' },
    { KEY_Y, 'y' },
    { KEY_Z, 'z' },
};

#define KEY_MAP_SIZE (sizeof(keyMap) / sizeof(KeyMap))

// Track previous state of keys to detect edges
static bool keyState[KEY_MAP_SIZE] = { 0 };

int DG_GetKey(int* pressed, unsigned char* key)
{
    for (int i = 0; i < KEY_MAP_SIZE; i++)
    {
        bool isDown = IsKeyDown(keyMap[i].raylibKey);
        if (isDown != keyState[i])
        {
            keyState[i] = isDown;
            *pressed = isDown ? 1 : 0;
            *key = keyMap[i].doomKey;
            return 1;
        }
    }
    return 0;
}

void DG_SetWindowTitle(const char * title)
{
    SetWindowTitle(title);
}

int main(int argc, char **argv)
{
    doomgeneric_Create(argc, argv);

    while (!WindowShouldClose())
    {
        doomgeneric_Tick();
    }
    
    CloseWindow();
    return 0;
}