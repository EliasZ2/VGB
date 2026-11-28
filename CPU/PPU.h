#include <cstdint>
#include "Memory.h"

class PPU {
    private:
    MemMap& memory;
    struct Sprite{
        uint8_t y_pos = 0;
        uint8_t x_pos = 0;
        uint8_t tile_number = 0;
        uint8_t spr_flags = 0;
    };
    // determines which section of the background is shown in the viewport
    uint8_t SCX = 0;
    uint8_t SCY = 0;
    // determines position of window on background
    uint8_t WX = 0;
    uint8_t WY = 0;
    // determines scanline the ppu is currently processing
    uint8_t LY = 0;
    // pixel FIFO - background and sprite fifos
    uint8_t bg_fifo = 0;
    uint8_t spr_fifo = 0;

    // hardware limit -- max 10 sprites per scanline
    Sprite oam_buf[10];
    int sprite_count = 0;

    void pixel_scan();
    void begin_draw();
    bool pixel_mode();

};