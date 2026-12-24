#include <text.h>
#include <time.h>
#include <img.h>
#include <ps2.h>
#include <fb.h>

#define BG_COLOR color(4, 128, 37)

#define SCANS_PER_SLEEP 10

#define TITLE_Y    40
#define SUBTITLE_Y 110

#define IMAGE_SCALE   14
#define IMAGE_SHIFT_X 130
#define IMAGE_SHIFT_Y 60

#define PRESS_Y 310
#define START_Y 410

#define START_DURATION (SECOND / 8)
#define MAX_DURATION   (SECOND - 200)

#define TEXT_COLOR_1 color(207, 207, 209)
#define TEXT_COLOR_2 color(255, 255, 255)

void menu_screen(fb_t* fb) {
    fb_paint(fb, BG_COLOR);

    text_t title = T(&font_sixtyfour, FB_WHITE, "SnakeOS Pro Max", .scale = 2);
    text_t subtitle = T(&font_zcool,  FB_WHITE, "(Extended 2027 edition)");

    text_t press = T(&font_zcool,     TEXT_COLOR_1, "Press SPACE", .scale = 2);
    text_t start = T(&font_sixtyfour, TEXT_COLOR_1, "TO START",    .scale = 2);

    u32 width = text_width(&title);
    u32 x = FB_WIDTH / 2 - width / 2;

    text_render(fb, &title,    point(x,     TITLE_Y));
    text_render(fb, &subtitle, point(x + 5, SUBTITLE_Y));

    img_render(fb, &img_snake,
        point(FB_WIDTH  - img_snake.w * IMAGE_SCALE - IMAGE_SHIFT_X,
              FB_HEIGHT - img_snake.h * IMAGE_SCALE - IMAGE_SHIFT_Y),
        IMAGE_SCALE, FB_WHITE);

    duration_t dur = START_DURATION;
    bool variable_name = false;
    while (true) {
        if (variable_name) {
            press.color = TEXT_COLOR_2;
            start.color = TEXT_COLOR_2;
            variable_name = false;
        } else {
            press.color = TEXT_COLOR_1;
            start.color = TEXT_COLOR_1;
            variable_name = true;
        }

        text_render(fb, &press, point(x, PRESS_Y));
        text_render(fb, &start, point(x, START_Y));

        for (u8 i = 0; i < SCANS_PER_SLEEP; ++i) {
            sleep(dur / SCANS_PER_SLEEP);
            if (!ps2_data_ready()) continue;

            ps2_scancode_t sc = ps2_scan();
            ps2_keycode_t kc = ps2_pressed(sc);
            if (kc == PS2_KC_SPACE)
                return;
        }

        dur = dur * 15 / 14;
        if (dur > MAX_DURATION)
            dur = MAX_DURATION;
    }
}
