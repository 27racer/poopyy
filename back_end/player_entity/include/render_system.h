#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include <cstdint>


static constexpr int SCREEN_WIDTH  = 80;
static constexpr int SCREEN_HEIGHT = 24;


static constexpr char CHAR_PLAYER   = '@';
static constexpr char CHAR_ENEMY    = 'E';
static constexpr char CHAR_EMPTY    = ' ';
static constexpr char CHAR_GROUND   = '#';
static constexpr char CHAR_BORDER_H = '-';
static constexpr char CHAR_BORDER_V = '|';


enum class RenderTag : uint8_t {
    PLAYER  = 0,
    ENEMY   = 1,
    GENERIC = 2
};


extern RenderTag render_tag[1000];
extern bool      has_rendertag[1000];


void render_frame();


void set_render_tag(uint32_t id, RenderTag tag);


void clear_render_tag(uint32_t id);

#endif // RENDER_SYSTEM_H
