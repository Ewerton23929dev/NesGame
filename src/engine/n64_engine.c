#include <rdpq.h>
#include <rdpq_mode.h>
#include <rdpq_rect.h>
#include <rdpq_attach.h>
#include <rdpq_text.h>

#include <display.h>
#include <stdbool.h>

#include <n64_engine.h>

static surface_t* g_display = NULL;

void N64_WindowsCreate(
    N64Windows* window,
    N64WindowsProp prop,
    void (*render)(N64Windows*),
    void (*tick)(N64Windows*)
)
{
    if (!window || !render) return;

    window->OnRender = render;
    window->OnTick = tick;
    window->prop = prop;
}
void N64_WindowsFlush(N64Windows* win)
{
    rdpq_set_scissor(
        win->prop.x,
        win->prop.y,
        win->prop.x + win->prop.w,
        win->prop.y + win->prop.h
    );
    win->OnRender(win);
    rdpq_set_scissor(0,0,320,240);
}
void N64_WindowsTick(N64Windows* win)
{
    if (!win->OnTick) return;
    win->OnTick(win);
}
void N64_EngineBegin(void)
{
    g_display = display_try_get();
    if (!g_display) return;
    rdpq_attach(g_display,NULL);
}
void N64_EngineEnd(void)
{
    if (!g_display) return;
    rdpq_detach();
    display_show(g_display);
    g_display = NULL;
}
bool N64_EngineReady(void)
{
    return g_display != NULL;
}

// DRAW INTERFACE
void N64_DrawClear(N64Windows* win, N64Color color)
{
    rdpq_set_mode_fill(RGBA32(color.r,color.g,color.b,color.a));
    rdpq_fill_rectangle(win->prop.x,win->prop.y,win->prop.x + win->prop.w, win->prop.y + win->prop.h);
}
void N64_DrawText(N64Windows *win, int x, int y, const char *msg) {
    rdpq_set_scissor(win->prop.x, win->prop.y, win->prop.x + win->prop.w, win->prop.y + win->prop.h);
    rdpq_text_print(NULL, 1, win->prop.x + x, win->prop.y + y, msg);
}