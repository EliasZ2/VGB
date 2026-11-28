#include "PPU.h"

// Sprite takes 4 bytes
// y-pos.   x-pos.   tile-no. spr-flag  
// 00000000 00000000 00000000 00000000
// sprites stored in $FE00-$FE9F

bool PPU::pixel_mode(){
    // return true enables tall mode
    uint8_t lcdc = memory.readByte(0xFF40);
    if (((lcdc & 0x04) >> 2) == 1){
        return true;
    } else {
        return false;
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