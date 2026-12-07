#include "PPU.h"

// Sprite takes 4 bytes
// y-pos.   x-pos.   tile-no. spr-flag  
// 00000000 00000000 00000000 00000000
// sprites stored in $FE00-$FE9F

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
        if (sprite_count > 10){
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

void PPU::bg_pixel_fetch(){
    // background pixel fetcher fetches 8 pixels at a time 
    // Step 1: fetch tile numbers
    uint16_t bg_tilemap_strt_addr = bg_tilemap_select() ? 0x9C00 : 0x9800;
    uint16_t bg_tilemap_end_addr = bg_tilemap_select() ? 0x9FFF : 0x9BFF;
    // SCX/8 allows for us to fetch where the viewport starts ...
    uint16_t x_viewport_offset = SCX/8;
    uint16_t y_viewport_offset = 32 * (((LY + SCY) & 0xFF) / 8);

    uint8_t fifo_data;

    // fetch tile number
    uint8_t tile_number = memory.readByte(bg_tilemap_strt_addr + bg_tile_count + x_viewport_offset + y_viewport_offset);
    bool addr_mode_8000 = tile_data_select();
    uint16_t tile_data_start_addr = addr_mode_8000 ? 0x8000 : 0x9000;
    uint16_t tile_number_base_addr = addr_mode_8000 ? tile_data_start_addr + (tile_number * 16) : tile_data_start_addr + (static_cast<int8_t>(tile_number) * 16);
    // fetch tile data low
    uint16_t low_tile_addr = tile_number_base_addr + 2 * ((LY + SCY) % 8);
    uint8_t low_tile_data = memory.readByte(low_tile_addr);
    // fetch tile data high
    uint8_t high_tile_data = memory.readByte(low_tile_addr + 1);

    uint8_t mixed_pixel;
    for(int i = 7; i >= 0; i--){
        mixed_pixel = (((high_tile_data >> i) & 1) << 1) | ((low_tile_data >> i) & 1);
        bg_fifo.push_back(static_cast<PixelColor>(mixed_pixel));
    }
    
    bg_tile_count++;
}

void PPU::window_pixel_fetch(){
    // window pixel fetcher fetches 8 pixels at a time 
    // Step 1: fetch tile numbers
    uint16_t window_tilemap_strt_addr = window_tilemap_select() ? 0x9C00 : 0x9800;
    uint16_t window_tilemap_end_addr = window_tilemap_select() ? 0x9FFF : 0x9BFF;
    uint16_t y_offset = 32 * (window_line_counter/8);

    uint8_t fifo_data;

    // fetch tile number
    uint8_t tile_number = memory.readByte(window_tilemap_strt_addr + window_tile_count + y_offset);
    bool addr_mode_8000 = tile_data_select();
    uint16_t tile_data_start_addr = addr_mode_8000 ? 0x8000 : 0x9000;
    uint16_t tile_number_base_addr = addr_mode_8000 ? tile_data_start_addr + (tile_number * 16) : tile_data_start_addr + (static_cast<int8_t>(tile_number) * 16);
    // fetch tile data low
    uint16_t low_tile_addr = tile_number_base_addr + 2 * (window_line_counter % 8);
    uint8_t low_tile_data = memory.readByte(low_tile_addr);
    // fetch tile data high
    uint8_t high_tile_data = memory.readByte(low_tile_addr + 1);
    uint8_t mixed_pixel;
    for(int i = 7; i >= 0; i--){
        mixed_pixel = (((high_tile_data >> i) & 1) << 1) | ((low_tile_data >> i) & 1);
        bg_fifo.push_back(static_cast<PixelColor>(mixed_pixel));
    }
    window_tile_count++;
}