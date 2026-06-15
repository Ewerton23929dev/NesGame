#include <libdragon.h>
#include <joypad.h>

#include <n64_engine.h>
#include <n64_timer.h>
#include <stdint.h>

typedef struct {
    float x, y;
    float angle;
    float vel_x, vel_y;
} Ship;
static Ship ship = {
    .x = 160.0f,  // centro da tela
    .y = 120.0f,
    .angle = 0.0f,
    .vel_x = 1.0f,
    .vel_y = 0.0f,
};

volatile joypad_inputs_t inputs = {0};

void N64_DrawInt(N64Windows *win, int x, int y, uint32_t value) {
    char buf[12];
    int i = 10;
    buf[11] = '\0';
    if (value == 0) {
        buf[i--] = '0';
    } else {
        while (value > 0 && i >= 0) {
            buf[i--] = '0' + (value % 10);
            value /= 10;
        }
    }
    N64_DrawText(win, x, y, &buf[i + 1]);
}

void ship_tick(N64Windows* win)
{
    if (inputs.btn.d_left)  ship.angle -= 0.05f;
    if (inputs.btn.d_right) ship.angle += 0.05f;

    if (inputs.btn.a) {
        ship.vel_x += cosf(ship.angle) * 0.2f;
        ship.vel_y += sinf(ship.angle) * 0.2f;
    }

    ship.vel_x *= 0.98f;
    ship.vel_y *= 0.98f;

    ship.x += ship.vel_x;
    ship.y += ship.vel_y;

    if (ship.x > 320) ship.x = 0;
    if (ship.x < 0)   ship.x = 320;
    if (ship.y > 240) ship.y = 0;
    if (ship.y < 0)   ship.y = 240;
}

void ship_render(N64Windows *win)
{
    N64_DrawClear(win,N64_BLACK);

    N64_DrawInt(win,10,10,display_get_fps());

    float r = 12.0f;
    float a = ship.angle;

    float x0 = ship.x + r * cosf(a);
    float y0 = ship.y + r * sinf(a);
    float x1 = ship.x + r * cosf(a + 2.5f);
    float y1 = ship.y + r * sinf(a + 2.5f);
    float x2 = ship.x + r * cosf(a - 2.5f);
    float y2 = ship.y + r * sinf(a - 2.5f);

    rdpq_set_mode_standard();
    rdpq_mode_combiner(RDPQ_COMBINER_SHADE);
    rdpq_set_scissor(
        win->prop.x, 
        win->prop.y, 
        win->prop.x + win->prop.w, 
        win->prop.y + win->prop.h
    );

    rdpq_triangle(&TRIFMT_SHADE,
        (float[]){x0, y0, 0, 1,  1,1,1,1},
        (float[]){x1, y1, 0, 1,  1,1,1,1},
        (float[]){x2, y2, 0, 1,  1,1,1,1}
    );
}

int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2, GAMMA_NONE, ANTIALIAS_RESAMPLE);
    joypad_init();
    rdpq_init();
    
    rdpq_font_t *font = rdpq_font_load_builtin(FONT_BUILTIN_DEBUG_VAR);
    rdpq_text_register_font(1, font);

    N64_RegistreTimerSystem();

    N64Windows game_view;
    N64WindowsProp prop_game = {
        .x = 0,
        .y = 0,
        .w = 320,
        .h = 240
    };
    N64_WindowsCreate(&game_view,prop_game,ship_render,ship_tick);

    while(1) {
        joypad_poll();
        inputs = joypad_get_inputs(JOYPAD_PORT_1);

        if (N64_GetTickPeding()) {
            N64_WindowsTick(&game_view);
            N64_ResetTickPeding();
        }
        
        N64_EngineBegin();
        if (N64_EngineReady()) {
            N64_WindowsFlush(&game_view);
            N64_EngineEnd();
        }
    }
}