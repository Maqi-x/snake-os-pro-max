#include <menu.h>

#include <text.h>
#include <time.h>
#include <img.h>
#include <fb.h>

#define BG_COLOR color(4, 128, 37)

#define TITLE_Y    25
#define SUBTITLE_Y 95

#define IMAGE_SCALE   14
#define IMAGE_SHIFT_X 35
#define IMAGE_SHIFT_Y 85

#define PRESS_Y 300
#define START_Y 400

void menu_screen(fb_t* fb) {
    fb_fill_rect(fb, rect(0, 0, fb->width, fb->height), BG_COLOR);

    sleep(SECOND);

    text_t title = T(&font_sixtyfour, FB_WHITE, "SnakeOS Pro Max", .scale = 2);
    text_t subtitle = T(&font_zcool,  FB_WHITE, "(Extended 2027 edition)");

    text_t press = T(&font_zcool,     FB_WHITE, "Press SPACE", .scale = 2);
    text_t start = T(&font_sixtyfour, FB_WHITE, "TO START",    .scale = 2);

    u32 width = text_width(&title);
    u32 x = fb->width / 2 - width / 2;

    text_render(fb, &title,    point(x,     TITLE_Y));
    text_render(fb, &subtitle, point(x + 5, SUBTITLE_Y));

    img_render(fb, &img_snake,
        point(fb->width  - img_snake.w * IMAGE_SCALE - IMAGE_SHIFT_X,
              fb->height - img_snake.h * IMAGE_SCALE - IMAGE_SHIFT_Y),
        IMAGE_SCALE);

    text_render(fb, &press, point(x, PRESS_Y));
    text_render(fb, &start, point(x, START_Y));
}
