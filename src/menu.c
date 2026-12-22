#include <menu.h>

#include <text.h>
#include <time.h>
#include <img.h>
#include <fb.h>

#define BG_COLOR color(4, 128, 37)

#define TITLE_Y    25
#define SUBTITLE_Y 95

#define IMAGE_SCALE   14
#define IMAGE_SHIFT_X 125
#define IMAGE_SHIFT_Y 80

#define PRESS_Y 300
#define START_Y 400

#define START_DURATION (SECOND / 8)
#define MAX_DURATION   (SECOND - 200)

#define TEXT_COLOR_1 color(207, 207, 209)
#define TEXT_COLOR_2 color(255, 255, 255)

void menu_screen(fb_t* fb) {
    fb_fill_rect(fb, rect(0, 0, fb->width, fb->height), BG_COLOR);

    text_t title = T(&font_sixtyfour, FB_WHITE, "SnakeOS Pro Max", .scale = 2);
    text_t subtitle = T(&font_zcool,  FB_WHITE, "(Extended 2027 edition)");

    text_t press = T(&font_zcool,     TEXT_COLOR_1, "Press SPACE", .scale = 2);
    text_t start = T(&font_sixtyfour, TEXT_COLOR_1, "TO START",    .scale = 2);

    u32 width = text_width(&title);
    u32 x = fb->width / 2 - width / 2;

    text_render(fb, &title,    point(x,     TITLE_Y));
    text_render(fb, &subtitle, point(x + 5, SUBTITLE_Y));

    img_render(fb, &img_snake,
        point(fb->width  - img_snake.w * IMAGE_SCALE - IMAGE_SHIFT_X,
              fb->height - img_snake.h * IMAGE_SCALE - IMAGE_SHIFT_Y),
        IMAGE_SCALE);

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

        sleep(dur);

        dur = dur * 15 / 14;
        if (dur > MAX_DURATION)
            dur = MAX_DURATION;
    }
}
