#include <stdlib.h>
/* ===== src/hud.c ===== */
#include "hud.h"
#include "game.h"
#include "needs.h"
#include "window.h"
#include "font.h"
#include <stdio.h>
#include <string.h>

static bool s_hud_initialized = false;

bool hud_init(void)
{
    if (s_hud_initialized)
        return true;
    
    if (!font_init() || !window_init())
        return false;
    
    s_hud_initialized = true;
    return true;
}

void hud_shutdown(void)
{
    if (!s_hud_initialized)
        return;
    
    font_shutdown();
    window_shutdown();
    s_hud_initialized = false;
}

static void draw_text_shadowed(const char *text, int x, int y, uint16_t color)
{
    uint16_t *fb = window_get_framebuffer();
    int w = window_get_width();
    int h = window_get_height();
    uint8_t *temp_buf = (uint8_t *)malloc(FONT_GLYPH_WIDTH * 128);
    
    if (!temp_buf)
        return;
    
    memset(temp_buf, 0, FONT_GLYPH_WIDTH * 128);
    font_render_text(text, temp_buf, FONT_GLYPH_WIDTH * 16, 128, 0, 0, 255);
    
    for (int gy = 0; gy < FONT_GLYPH_HEIGHT; gy++) {
        for (int gx = 0; gx < (int)strlen(text) * FONT_GLYPH_WIDTH; gx++) {
            uint8_t alpha = temp_buf[gy * FONT_GLYPH_WIDTH * 16 + gx];
            if (alpha > 128) {
                int px = x + gx;
                int py = y + gy;
                if (px >= 0 && px < w && py >= 0 && py < h) {
                    fb[py * w + px] = color;
                }
                if (px + 1 < w && py < h) {
                    fb[py * w + px + 1] = HUD_BG_COLOR;
                }
            }
        }
    }
    free(temp_buf);
}

static void draw_filled_rect(int x, int y, int w, int h, uint16_t color)
{
    uint16_t *fb = window_get_framebuffer();
    int fw = window_get_width();
    int fh = window_get_height();
    
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > fw) w = fw - x;
    if (y + h > fh) h = fh - y;
    if (w <= 0 || h <= 0) return;
    
    for (int row = 0; row < h; row++) {
        uint16_t *dst = &fb[(y + row) * fw + x];
        for (int col = 0; col < w; col++)
            dst[col] = color;
    }
}

static void draw_rect_border(int x, int y, int w, int h, uint16_t color)
{
    draw_filled_rect(x, y, w, 1, color);
    draw_filled_rect(x, y + h - 1, w, 1, color);
    draw_filled_rect(x, y, 1, h, color);
    draw_filled_rect(x + w - 1, y, 1, h, color);
}

static void draw_need_bar(const char *label, float value, uint16_t bar_color, int bar_index)
{
    int bar_y = HUD_BAR_Y_START + bar_index * (HUD_BAR_HEIGHT + HUD_BAR_SPACING);
    int label_x = HUD_BAR_X;
    int bar_x = HUD_BAR_X + HUD_LABEL_WIDTH + 4;
    int bar_w = HUD_BAR_WIDTH;
    
    char label_buf[16];
    snprintf(label_buf, sizeof(label_buf), "%s:", label);
    draw_text_shadowed(label_buf, label_x, bar_y + 1, HUD_TEXT_COLOR);
    
    draw_filled_rect(bar_x, bar_y, bar_w, HUD_BAR_HEIGHT, HUD_BAR_BG_COLOR);
    draw_rect_border(bar_x, bar_y, bar_w, HUD_BAR_HEIGHT, HUD_BAR_BORDER);
    
    int fill_w = (int)((value / 100.0f) * (bar_w - 2));
    if (fill_w > 0)
        draw_filled_rect(bar_x + 1, bar_y + 1, fill_w, HUD_BAR_HEIGHT - 2, bar_color);
    
    char val_buf[8];
    snprintf(val_buf, sizeof(val_buf), "%d%%", (int)value);
    draw_text_shadowed(val_buf, bar_x + bar_w + 6, bar_y + 1, HUD_TEXT_COLOR);
}

void hud_render(int selected)
{
    if (!s_hud_initialized)
        return;
    
    GameState *gs = game_get_state();
    if (!gs)
        return;
    
    uint16_t *fb = window_get_framebuffer();
    int fw = window_get_width();
    int fh = window_get_height();
    
    draw_filled_rect(0, 0, fw, HUD_TOP_HEIGHT, HUD_BG_COLOR);
    draw_filled_rect(0, HUD_TOP_HEIGHT, fw, 1, HUD_BAR_BORDER);
    
    char top_text[128];
    const char *day_name = game_get_day_name();
    const char *phase_name = game_get_phase_name(gs->current_phase);
    snprintf(top_text, sizeof(top_text), "Dia %d - %s - %s", gs->current_day, day_name, phase_name);
    draw_text_shadowed(top_text, 10, 8, HUD_TEXT_COLOR);
    
    if (selected >= 0 && selected < GAME_MAX_PARTICIPANTS) {
        Participant *p = game_get_participant(selected);
        if (p && p->state == PARTICIPANT_STATE_ALIVE) {
            Needs needs;
            needs_init(&needs);
            
            char part_text[64];
            snprintf(part_text, sizeof(part_text), "Participante: %s", p->name);
            draw_text_shadowed(part_text, fw - 200, 8, HUD_TEXT_COLOR);
            
            draw_need_bar("Fome", 100.0f - needs.hunger, HUD_HUNGER_COLOR, 0);
            draw_need_bar("Sono", 100.0f - needs.sleep, HUD_SLEEP_COLOR, 1);
            draw_need_bar("Higiene", 100.0f - needs.hygiene, HUD_HYGIENE_COLOR, 2);
            draw_need_bar("Social", 100.0f - needs.fun, HUD_SOCIAL_COLOR, 3);
        }
    }
}
