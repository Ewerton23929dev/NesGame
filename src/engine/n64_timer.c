#include <interrupt.h>
#include <n64sys.h>

#include <stdint.h>
#include <stdbool.h>

static volatile bool tick_peding = false;
static volatile uint32_t frame = 0;

static void vi_handle(void) {
    tick_peding = true;
    frame++;
}

void N64_RegistreTimerSystem() {
    register_VI_handler(vi_handle);
}

volatile bool N64_GetTickPeding() {
    return tick_peding;
}

void N64_ResetTickPeding() {
    tick_peding = false;
}

volatile uint32_t N64_GetFrame() {
    return frame;
}