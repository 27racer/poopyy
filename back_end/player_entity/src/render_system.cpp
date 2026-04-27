#include "render_system.h"
#include "player_entity_creator.h"   
#include "components.h"             

#include <cstdio>
#include <cstring>


RenderTag render_tag[MAX_ENTITIES];
bool      has_rendertag[MAX_ENTITIES];


static char screen[SCREEN_HEIGHT][SCREEN_WIDTH];

static void clear_buffer() {
    for (int row = 0; row < SCREEN_HEIGHT; ++row) {
        for (int col = 0; col < SCREEN_WIDTH; ++col) {
            if (row == 0 || row == SCREEN_HEIGHT - 1) {
                screen[row][col] = CHAR_BORDER_H;
            } else if (col == 0 || col == SCREEN_WIDTH - 1) {
                screen[row][col] = CHAR_BORDER_V;
            } else {
                screen[row][col] = CHAR_EMPTY;
            }
        }
    }
}

static void draw_ground() {
    int ground_row = SCREEN_HEIGHT - 2;
    for (int col = 1; col < SCREEN_WIDTH - 1; ++col) {
        screen[ground_row][col] = CHAR_GROUND;
    }
}


static int clamp(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static char char_for_tag(RenderTag tag) {
    switch (tag) {
        case RenderTag::PLAYER:  return CHAR_PLAYER;
        case RenderTag::ENEMY:   return CHAR_ENEMY;
        default:                 return '?';
    }
}


static void stamp_entity(uint32_t id) {
    if (!has_position[id]) return;    

    int x = position[id].x;
    int y = position[id].y;
    char ch = has_rendertag[id] ? char_for_tag(render_tag[id]) : '?';

    int w = 1, h = 1;
    if (has_bounding[id]) {
        w = bounding[id].size_x > 0 ? bounding[id].size_x : 1;
        h = bounding[id].size_y > 0 ? bounding[id].size_y : 1;
    }

  
    for (int dy = 0; dy < h; ++dy) {
        for (int dx = 0; dx < w; ++dx) {
            int col = clamp(x + dx, 1, SCREEN_WIDTH  - 2);
            int row = clamp(y + dy, 1, SCREEN_HEIGHT - 2);
            if (screen[row][col] == CHAR_EMPTY) {
                screen[row][col] = ch;
            }
        }
    }
}


static void draw_health_overlay(uint32_t id) {
    if (!has_health[id] || !has_position[id]) return;

    int x = position[id].x;
    int y = position[id].y - 1;   

    int hp = health[id].hp;
    if (hp <= 0) return;


    char buf[16];
    int  len = snprintf(buf, sizeof(buf), "[%d]", hp);

    for (int i = 0; i < len; ++i) {
        int col = clamp(x + i, 1, SCREEN_WIDTH  - 2);
        int row = clamp(y,     1, SCREEN_HEIGHT - 2);
        screen[row][col] = buf[i];
    }
}


static void flush_buffer() {
  
    fputs("\033[H", stdout);

    for (int row = 0; row < SCREEN_HEIGHT; ++row) {
        for (int col = 0; col < SCREEN_WIDTH; ++col) {
            putchar(screen[row][col]);
        }
        putchar('\n');
    }

    fflush(stdout);
}



void render_frame() {
    clear_buffer();
    draw_ground();

    
    for (uint32_t id = 0; id < MAX_ENTITIES; ++id) {
        if (!entity_alive(id))    continue;
        if (!has_rendertag[id])   continue;

        stamp_entity(id);
        draw_health_overlay(id);
    }

    flush_buffer();
}

void set_render_tag(uint32_t id, RenderTag tag) {
    if (id >= MAX_ENTITIES) return;
    render_tag[id]    = tag;
    has_rendertag[id] = true;
}

void clear_render_tag(uint32_t id) {
    if (id >= MAX_ENTITIES) return;
    has_rendertag[id] = false;
}
