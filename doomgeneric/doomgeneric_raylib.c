/*
    Doomgeneric Raylib port

    @F1r3f0x - 2026
*/

#include "raylib.h"

// 1. Snapshot Raylib's unique key codes before Doom hijacks the names
const int RL_KEY_ENTER     = KEY_ENTER;     // Saves 257
const int RL_KEY_ESCAPE    = KEY_ESCAPE;    // Saves 256
const int RL_KEY_TAB       = KEY_TAB;       // Saves 258
const int RL_KEY_BACKSPACE = KEY_BACKSPACE; // Saves 259

// 2. NOW include the Doom headers. 
// Doom will overwrite the KEY_ macros, but your RL_ variables are safe.
#include "doomgeneric.h"
#include "doomkeys.h"

#include <stdio.h>
#include <ctype.h>


#define SCREEN_WIDTH  1024
#define SCREEN_HEIGHT 768



static Texture2D texture;
static Image image;

/*
    Initialize your platfrom (create window, framebuffer, etc...).
*/
void DG_Init()
{
    // Initialize Raylib window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Doom Generic - Raylib");
    SetExitKey(KEY_NULL); // Ignore ESC to close the aplication.
    SetTargetFPS(0); // Doomgeneric controls the ticks correctly at 35 fps.

    // Create an image for the framebuffer
    // Doomgeneric outputs XRGB8888 (32-bit)
    image = GenImageColor(DOOMGENERIC_RESX, DOOMGENERIC_RESY, BLACK);
    image.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    texture = LoadTextureFromImage(image);

    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
}

/*
    Initialize your platfrom (create window, framebuffer, etc...).`
*/
void DG_DrawFrame()
{
    // Color Swap (Red/Blue)
    // We need to swap the red and blue channels because DOOM generics uses XRGB but Raylib expects RGBA
    uint32_t *pixels = (uint32_t *)DG_ScreenBuffer; // Get a 32bit pointer to the pixels on the doomgeneric fb
    for (int i = 0; i < DOOMGENERIC_RESX * DOOMGENERIC_RESY; i++) // Iterate, size is fb height x fb width
    {
        uint32_t p = pixels[i]; // Var for a single pixel data
        // Extract channels and swap Red and Blue, then force Alpha to 255 (0xFF)
        uint8_t b = (p & 0xFF);        // blue is right at the bottom 0x000000BB
        uint8_t g = (p >> 8) & 0xFF;   // green is at the middle 0x0000GG00
        uint8_t r = (p >> 16) & 0xFF;  // red is at the beginning 0x00RR0000
        // The alpha channel is the first byte 0xAA000000

        // We rearrenge and generate a new corrected pixel
                  //    Alpha    /   blue     /  green  / red
        pixels[i] = (0xFF << 24) | (b << 16) | (g << 8) | r; 
    }

    // Update the texture with the buffer from doomgeneric
    UpdateTexture(texture, DG_ScreenBuffer);

    // Drawing
    BeginDrawing();
        ClearBackground(BLACK);  // Clear window
        
        // Draw the texture scaled to the window size
        DrawTexturePro(texture, 
            (Rectangle){0, 0, (float)texture.width, (float)texture.height},
            (Rectangle){0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
            (Vector2){0, 0}, 0.0f, WHITE
        );

    EndDrawing();
}


/*
    Sleep in milliseconds.
*/
void DG_SleepMs(uint32_t ms)
{
    WaitTime((double)ms / 1000.0);
}


/*
    The ticks passed since launch in milliseconds.
*/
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
    { RL_KEY_ESCAPE,    KEY_ESCAPE },
    { RL_KEY_ENTER,     KEY_ENTER },
    { RL_KEY_TAB,       KEY_TAB },
    { RL_KEY_BACKSPACE, KEY_BACKSPACE },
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
    { KEY_PAUSE, KEY_PAUSE },
    { KEY_LEFT_CONTROL, KEY_FIRE },
    { KEY_RIGHT_CONTROL, KEY_RCTRL },
    { KEY_LEFT_SHIFT, KEY_RSHIFT },
    { KEY_RIGHT_SHIFT, KEY_RSHIFT },
    { KEY_LEFT_ALT, KEY_LALT },
    { KEY_RIGHT_ALT, KEY_LALT },
    { KEY_SPACE, KEY_USE },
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


/*
    Provide keyboard events.
*/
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
            printf("Key: %d, Pressed: %d\n", *key, *pressed);
            return 1;
        }
    }
    return 0;
}


/*
    Not required. This is for setting the window title as Doom sets this from WAD file.
*/
void DG_SetWindowTitle(const char * title)
{
    SetWindowTitle(title);
}


/*
    At start, call doomgeneric_Create().
    In a loop, call doomgeneric_Tick().
*/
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