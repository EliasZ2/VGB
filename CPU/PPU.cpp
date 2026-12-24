#include "PPU.h"
#include "Display.h"

// Sprite takes 4 bytes
// y-pos.   x-pos.   tile-no. spr-flag  
// 00000000 00000000 00000000 00000000
// sprites stored in $FE00-$FE9F

PPU::PPU(MemMap& memory) : memory(memory), drawing_mode(DrawingMode::mode_2), fetcher_state(FetcherState::get_tile){
    SCX = memory.readByte(0xFF43);
    SCY = memory.readByte(0xFF42);
    WX = memory.readByte(0xFF4B);
    WY = memory.readByte(0xFF4A);
}

void PPU::reset_scanline(){
    current_pixel_index = 0;
    dot_count = 0;
    pixel_source = PixelSource::background;
    bg_fifo = {};
    spr_fifo = {};
    sprite_count = 0;
    bg_tile_count = 0;
    if (window_pixel_drawn){
        window_line_counter++;
    }
}

// resets only internal PPU vars
void PPU::reset_frame(){
    current_pixel_index = 0;
    dot_count = 0;
    pixel_source = PixelSource::background;
    drawing_mode = DrawingMode::mode_2;
    bg_fifo = {};
    spr_fifo = {};
    sprite_count = 0;
    bg_tile_count = 0;
    window_tile_count = 0;
    window_line_counter = 0;
    window_pixel_drawn = false;
    LY = 0;
    fetcher_tick_count = 0;
    discard_count = 0;
}

bool PPU::pixel_mode(){
    // return true enables tall mode looks for bit 2
    uint8_t lcdc = memory.readByte(0xFF40);
    if ((lcdc & 0x04) > 0){
        return true;
    } else {
        return false;
    }
}

// background and window tilemap select
bool PPU::bg_tilemap_select(){
    // Chooses bakground tile map looks for bit 3 - if true: $9C00-$9FFF else $9800-$9BFF
    uint8_t lcdc = memory.readByte(0xFF40);
    if ((lcdc & 0x08) > 0){
        return true;
    } else {
        return false;
    }
}

bool PPU::tile_data_select(){
    // if true $8000 addressing otherwise $8800
    uint8_t lcdc = memory.readByte(0xFF40);
    if ((lcdc & 0x10) > 0){
        return true;
    } else {
        return false;
    }
}

bool PPU::window_tilemap_select(){
    // Chooses window tile map looks for bit 5 - if true: $9C00-$9FFF else $9800-$9BFF
    uint8_t lcdc = memory.readByte(0xFF40);
    if ((lcdc & 0x40) > 0){
        return true;
    } else {
        return false;
    }
}

bool PPU::window_enable(){
    uint8_t lcdc = memory.readByte(0xFF40);
    if ((lcdc & 0x20) > 0){
        return true;
    } else {
        return false;
    }
}

bool PPU::bg_to_win(){
    return (window_enable() && (LY >= WY) && current_pixel_index >= (WX - 7));
}

int PPU::return_color(PixelColor color){
    switch (color)
    {
    case white:
        return 0xFFFFFFFF;
    case dark_gray:
        return 0xFF494949;
    case light_gray:
        return 0xFFC3C3C3;    
    case black:
        return 0xFF000000;
    default:
        return 0x00FFFFFF;
    }
}

void PPU::pixel_scan(){
    sprite_count = 0;

    for(int i = 0xFE00; i <= 0xFE9C; i += 4){
        if (sprite_count >= 10){
            break;
        }

        Sprite sprite;
        sprite.y_pos = memory.readByte(i);
        sprite.x_pos = memory.readByte(i + 1);
        sprite.tile_number = memory.readByte(i + 2);
        sprite.spr_flags = memory.readByte(i + 3);

        uint8_t sprite_height = pixel_mode() ? 16 : 8;

        if (sprite.x_pos == 0 || (LY + 16) < sprite.y_pos || (LY + 16) >= (sprite.y_pos + sprite_height)){
            continue;
        } else {
            oam_buf[sprite_count] = sprite;
        }

        sprite_count++;
    }
}

void PPU::fetch_tile_number(){
    uint16_t tilemap_start_addr;
    uint16_t tile_x;
    uint16_t tile_y;

    if(pixel_source == PixelSource::background){
        tilemap_start_addr = bg_tilemap_select() ? 0x9C00 : 0x9800;
        // SCX/8 allows for us to fetch where the viewport starts ...
        tile_x = (bg_tile_count + SCX/8) & 0x1f;
        tile_y = 32 * (((LY + SCY) & 0xFF) / 8);
    } else {
        // window pixel fetcher fetches 8 pixels at a time
        tilemap_start_addr = window_tilemap_select() ? 0x9C00 : 0x9800;
        tile_x = window_tile_count & 0x1f;
        tile_y = 32 * (window_line_counter/8);
    }
    fetched_tile_number = memory.readByte(tilemap_start_addr + tile_x + tile_y);
}

void PPU::fetch_tile_low(){
    bool addr_mode_8000 = tile_data_select();
    uint16_t tile_data_start_addr = addr_mode_8000 ? 0x8000 : 0x9000;
    uint16_t tile_number_base_addr = addr_mode_8000 ? tile_data_start_addr + (fetched_tile_number * 16) : tile_data_start_addr + (static_cast<int8_t>(fetched_tile_number) * 16);

    if(pixel_source == PixelSource::background){
        low_tile_addr = tile_number_base_addr + 2 * ((LY + SCY) % 8);
    } else {
        low_tile_addr = tile_number_base_addr + 2 * (window_line_counter % 8);
    }

    low_tile_data = memory.readByte(low_tile_addr);
}

void PPU::fetch_tile_high(){
    high_tile_data = memory.readByte(low_tile_addr + 1);
}

void PPU::push_tile_pixels(){
    if(!bg_fifo.empty()){
        return;
    }
    uint8_t mixed_pixel;
    for(int i = 7; i >= 0; i--){
        mixed_pixel = (((high_tile_data >> i) & 1) << 1) | ((low_tile_data >> i) & 1);
        bg_fifo.push(mixed_pixel);
    }

    if(pixel_source == PixelSource::background){
        bg_tile_count++;
    } else {
        window_tile_count++;
    }
}

void PPU::push_pixel(){
    // initiate wrap around
    if(current_pixel_index >= 160){
        return;
    }

    if (pixel_source == PixelSource::background && bg_to_win()){
        // reset bg fifo start fetching window pixels
        pixel_source = PixelSource::window;
        bg_fifo = {};
        window_tile_count = 0;
        fetcher_state = FetcherState::get_tile;
        window_pixel_drawn = true;

        return;
    }

    if(bg_fifo.empty()){
        return;
    }

    if(discard_count > 0){
        bg_fifo.pop();
        discard_count--;
        return;
    }
    uint32_t pixel_color = return_color(static_cast<PixelColor>(bg_fifo.front()));
    // push pixel to lcd
    putpixel(current_pixel_index, LY, pixel_color);
    bg_fifo.pop();
    current_pixel_index++;
    WX = memory.readByte(0xFF4B);
}

void PPU::tick_fetcher(){
    // Simulated delay - each fetcher operation takes 2 dots
    fetcher_tick_count++;

    if(fetcher_tick_count < 2){
        return;
    }

    fetcher_tick_count = 0;

    switch (fetcher_state)
    {
        case FetcherState::get_tile:
            fetch_tile_number();
            fetcher_state = FetcherState::get_data_low;
            break;

        case FetcherState::get_data_low:
            fetch_tile_low();
            fetcher_state = FetcherState::get_data_high;
            break;

        case FetcherState::get_data_high:
            fetch_tile_high();
            fetcher_state = FetcherState::push;
            break;    

        case FetcherState::push:
            push_tile_pixels();
            fetcher_state = FetcherState::get_tile;
            break;

    }       
}

// H-blank mode, padding time cycles to 456 - ppu is paused during this time
void PPU::mode_0(){

    WY = memory.readByte(0xFF4A);

    if(dot_count < 456){
        return;
    }

    LY++;

    reset_scanline();

    if(LY == 143){
        present_frame();
        drawing_mode = DrawingMode::mode_1;
    } else {
        drawing_mode = DrawingMode::mode_2;
    }
}

// Fills out last 10 pseudo scan lines - 456 per line x 10
void PPU::mode_1(){
    if (dot_count < 456){
        return;
    }
    LY++;
    dot_count = 0;

    if(LY >= 154){
        reset_frame();
        return;
    }
}

void PPU::mode_2(){
    // sprite search
    if(dot_count < 80){
        return;
    }

    drawing_mode = DrawingMode::mode_3;
    fetcher_state = FetcherState::get_tile;
}

// Drawing - also includes background/window fetching - should consume 1 dot
void PPU::mode_3(){
    tick_fetcher();
    push_pixel();

    if (current_pixel_index >= 160){
        drawing_mode = DrawingMode::mode_0;
    }
}

void PPU::tick(){
    dot_count++;
    switch(drawing_mode){
        case DrawingMode::mode_0:
            mode_0();
            break;
        case DrawingMode::mode_1:
            mode_1();
            break;
        case DrawingMode::mode_2:
            mode_2();
            break;
        case DrawingMode::mode_3:
            mode_3();                           
            break;
    }
}

void PPU::sprite_fetch(){

}

void PPU::mix_pixels(){

}
