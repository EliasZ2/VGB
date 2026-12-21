#include <cstdint>
#include <queue>
#include "Memory.h"

class PPU {
    public:
        PPU(MemMap& memory);
        void tick();

        // determines which section of the background is shown in the viewport
        uint8_t SCX = 0;
        uint8_t SCY = 0;
        // determines position of window on background
        uint8_t WX = 0;
        uint8_t WY = 0;

    private:
        MemMap& memory;

        enum class DrawingMode {
            mode_0,
            mode_1,
            mode_2,
            mode_3
        };
        DrawingMode drawing_mode;
        void mode_0();
        void mode_1();
        void mode_2();
        void mode_3();

        enum PixelColor: uint8_t{
            white,
            dark_gray,
            light_gray,
            black
        };

        enum class FetcherState {
            get_tile,
            get_data_low,
            get_data_high,
            push
        };

        void tick_fetcher();
        FetcherState fetcher_state;
        uint8_t fetcher_index = 0;

        enum class PixelSource {
            background,
            window
        };

        PixelSource pixel_source = PixelSource::background;

        struct Sprite{
            uint8_t y_pos = 0;
            uint8_t x_pos = 0;
            uint8_t tile_number = 0;
            uint8_t spr_flags = 0;
        };

        // determines scanline the ppu is currently processing
        uint8_t LY = 0;
        // pixel FIFO - background and sprite fifos
        std::queue<uint8_t> bg_fifo{};
        std::queue<uint8_t> spr_fifo{};

        // hardware limit -- max 10 sprites per scanline
        Sprite oam_buf[10];
        int sprite_count = 0;

        // internal fetcher counts
        int bg_tile_count = 0;
        int window_tile_count = 0;

        uint16_t window_line_counter = 0;
        bool window_pixel_drawn = false;
        uint8_t current_pixel_index = 0;
        uint8_t y_condition = 0;

        uint16_t dot_count = 0;

        // Fetcher state functions and vars
        void fetch_tile_number();
        void fetch_tile_low();
        void fetch_tile_high();
        void push_tile_pixels();
        uint8_t fetched_tile_number;
        uint16_t low_tile_addr;
        uint8_t low_tile_data;
        uint8_t high_tile_data;
        uint8_t fetcher_tick_count = 0;
        uint8_t discard_count = 0;

        void pixel_scan();
        bool pixel_mode();
        bool bg_tilemap_select();
        bool window_tilemap_select();
        bool window_enable();
        bool bg_to_win();
        bool tile_data_select();
        void sprite_fetch();
        void mix_pixels();
        void push_pixel();
        int return_color(PixelColor color);

        void reset_scanline();
};