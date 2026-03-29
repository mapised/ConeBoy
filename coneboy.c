#include <gb/gb.h>
#include <gbdk/console.h>
#include <stdint.h>
#include <stdio.h>

uint8_t cone[] =
{
  0x00,0x00,0x01,0x01,0x01,0x01,0x01,0x01,
  0x02,0x03,0x02,0x03,0x02,0x03,0x04,0x07,
  0x04,0x04,0x04,0x04,0x08,0x08,0x0B,0x0C,
  0x0B,0x0C,0x30,0x3F,0x7F,0x40,0x3F,0x3F,
  0x00,0x00,0x80,0x80,0x80,0x80,0x80,0x80,
  0xC0,0x40,0xC0,0x40,0xC0,0x40,0xE0,0x20,
  0x20,0x20,0x20,0x20,0x10,0x10,0xF0,0x10,
  0xF0,0x10,0x7C,0x8C,0xFE,0x02,0xFC,0xFC,
  0xFF,0xFF,0xC0,0xFF,0x80,0xFF,0x80,0xFF,
  0x80,0xFF,0x80,0xFF,0x80,0xFF,0x80,0xFF
};

// values
int8_t direction;
uint8_t joydata, olddata;
uint8_t conex, speed;
uint16_t stacks, score;

// constants
#define XMIN (80) - 30
#define XMAX (80) + 30

const unsigned char HUD[] = " score: %d";

void init_cone(uint8_t n) {
    set_sprite_tile((n << 2), 0);
    set_sprite_tile((n << 2) + 1, 1);
    set_sprite_tile((n << 2) + 2, 2);
    set_sprite_tile((n << 2) + 3, 3);
}

inline void draw_cone(uint8_t n, uint8_t x, uint8_t y) {
    move_sprite((n << 2), x, y);
    move_sprite((n << 2) + 1, x, y + 8);
    move_sprite((n << 2) + 2, x + 8, y);
    move_sprite((n << 2) + 3, x + 8, y + 8);
}

void init_stack(uint8_t n) {
    set_sprite_tile(8 + (n << 1), 1);
    set_sprite_tile(9 + (n << 1), 3);
}

inline void draw_stack(uint8_t n, uint8_t x, uint8_t y) {
    move_sprite(8 + (n << 1), x, y);
    move_sprite(9 + (n << 1), x + 8, y);
}

void main(void) {
    // turn on sound
        NR52_REG = 0x80;
    NR50_REG = 0x77;
    NR51_REG = 0xFF;
    // load tiles
    set_sprite_data(0, 4, cone);
    // draw two cones
    for (int8_t i = 0; i <= 1; i++) {
        init_cone(i);
    }
    // draw five half cones
    for (int8_t i = 0; i <= 9; i++) {
        init_stack(i);
    }
    SHOW_SPRITES;

    // init variables
    conex = 80;
    speed = 1;
    direction = 1;
    score = 0;

    printf(HUD, score);

    while(1) {
        conex += (direction * speed);
        
        if (conex < XMIN) {
            direction = 1;
        } else if (conex > XMAX) {
            direction = -1;
        }

        stacks = score;
        if (stacks >= 11) {
            stacks = 10;
        }

        draw_cone(0, conex, (150 - 8) - (8 * stacks) - 32);
        for (int8_t i = 0; i < stacks; i++) {
            draw_stack(i, 80, (150) - (8 * i));
        }
        draw_cone(1, 80, (150 - 8) - (8 * (stacks)));

        joydata = joypad();
        
        if ((joydata & J_UP) && !(olddata & J_UP)) { 
            if ((conex > 65) && (conex < 95)) {
                score += 1;
                conex = 80;
                if (speed < 5) {
                    speed += 1;
                }
                gotoxy(0, 0); printf(HUD, score);

                NR10_REG=0X00;
                NR11_REG=0X81;
                NR12_REG=0X43;
                NR13_REG=0X73;
                NR14_REG=0X86;
            } else {
                reset();
            }
		}
        olddata = joydata;

        wait_vbl_done();
        vsync();
    }
}