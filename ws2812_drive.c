#include "pico/stdlib.h"
#include "hardware/pio.h"


static const uint16_t ws2812_program_instructions[] = {
    0x6221, // 0: pull   block           side 0 [2] 
    0x1123, // 1: out    x, 32           side 0 [1] 
    0x1400, // 2: jmp    !x, 0           side 1     
    0xa442, // 3: set    y, 2            side 0 [4] 
    0xa042, // 4: set    y, 2            side 0     
    0x1800, // 5: jmp    0               side 1 [8] 
};

static const struct pio_program ws2812_program = {
    .instructions = ws2812_program_instructions,
    .length = 6,
    .origin = -1,
};

void ws2812_init(PIO pio, uint sm, uint pin) {
    pio_gpio_init(pio, pin);
    pio_sm_config c = pio_get_default_sm_config();
    sm_config_set_sideset(&c, 1, false, false);
    sm_config_set_out_shift(&c, false, true, 24);
    pio_sm_init(pio, sm, pio_add_program(pio, &ws2812_program), &c);
    pio_sm_set_enabled(pio, sm, true);
}

int main() {
    PIO pio = pio0;
    uint sm = 0;
    ws2812_init(pio, sm, 23);

    while (true) {
        pio_sm_put_blocking(pio, sm, 0x00FF0000); // 红色
        sleep_ms(500);
        pio_sm_put_blocking(pio, sm, 0x0000FF00); // 绿色
        sleep_ms(500);
        pio_sm_put_blocking(pio, sm, 0x000000FF); // 蓝色
        sleep_ms(500);
    }
}