#include <cstdint>
#include <vector>
#include "Memory.h"

class PPU {
    private:
    MemMap& memory;

    enum PixelColor: uint8_t{
        white,
        dark_gray,
        light_gray,
        black
    };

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
    std::vector<uint8_t> bg_fifo{};
    std::vector<uint8_t> spr_fifo{};

    // hardware limit -- max 10 sprites per scanline
    Sprite oam_buf[10];
    int sprite_count = 0;
    // internal fetcher count
    int bg_tile_count = 0;
    int window_tile_count = 0;
    uint16_t window_line_counter = 0;

    void pixel_scan();
    void begin_draw();
    bool pixel_mode();
    bool bg_tilemap_select();
    bool window_tilemap_select();
    bool tile_data_select();
    void bg_pixel_fetch();
    void window_pixel_fetch();
    int return_color(PixelColor color);

};