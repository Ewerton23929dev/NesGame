#ifndef N64_ENGINE_API_H
#define N64_ENGINE_API_H
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    int x, y, w, h;
} N64WindowsProp;
typedef struct N64Windows_T {
    N64WindowsProp prop;
    void (*OnRender)(struct N64Windows_T*);
    void (*OnTick)(struct N64Windows_T*);
} N64Windows;
typedef struct {
    uint8_t r, g, b, a;
} N64Color;
#define N64_COLOR(r, g, b, a) ((N64Color){r, g, b, a})

#define N64_RED     N64_COLOR(255, 0,   0,   255)
#define N64_GREEN   N64_COLOR(0,   255, 0,   255)
#define N64_BLUE    N64_COLOR(0,   0,   255, 255)
#define N64_BLACK   N64_COLOR(0,   0,   0,   255)
#define N64_WHITE   N64_COLOR(255, 255, 255, 255)

#define N64_TO_RGBA32(c) RGBA32((c).r, (c).g, (c).b, (c).a)

void N64_WindowsCreate(
    N64Windows* window,
    N64WindowsProp prop,
    void (*render)(N64Windows*),
    void (*tick)(N64Windows*)
);
void N64_WindowsFlush(N64Windows* win);
void N64_WindowsTick(N64Windows* win);

void N64_EngineBegin(void);
void N64_EngineEnd(void);
bool N64_EngineReady(void);

void N64_DrawClear(N64Windows* win, N64Color color);
void N64_DrawText(N64Windows* win, int x, int y, const char* msg);

#endif