#include <halt.h>

#include <text.h>
#include <img.h>
#include <str.h>

#define BG_COLOR   color(28, 1, 5)
#define TEXT_COLOR color(232, 78, 52)

#define TITLE_Y  40
#define REASON_Y 135

#define IMAGE_SCALE 7
#define IMAGE_SHIFT_X 60
#define IMAGE_SHIFT_Y 60

#define WDID_X 60
#define WDID_BASE_Y 300

#define MAX_LEN 57

_Noreturn void panic(fb_t* fb, const char* msg) {
    if (strlen(msg) > MAX_LEN) {
        panic(fb, "panic message too long (>= 58)");
    }

    fb_paint(fb, BG_COLOR);

    img_render(fb, &img_panic,
        point(FB_WIDTH  - img_panic.w * IMAGE_SCALE - IMAGE_SHIFT_X,
              FB_HEIGHT / 2 - img_panic.h * IMAGE_SCALE / 2 + IMAGE_SHIFT_Y),
        IMAGE_SCALE, FB_WHITE);

    text_t panic = T(&font_sixtyfour, TEXT_COLOR, "SNAKE PANIC", .scale = 3);

    u32 x = FB_WIDTH / 2 - text_width(&panic) / 2;
    text_render(fb, &panic, point(x, TITLE_Y));

    text_t reason = T(&font_zcool, TEXT_COLOR, "REASON:");
    text_render(fb, &reason, point(x + 5, REASON_Y));

    text_t message = Td(&font_zcool, FB_WHITE, msg);
    text_render(fb, &message, point(x + 5 + text_width(&reason) + 5, REASON_Y - 3));

    text_t wdid[] = {
        T(&font_zcool, TEXT_COLOR,     "This shouldn't have happened."),
        T(&font_zcool, FB_WHITE,       "If you want (trust me, you do),"),
        T(&font_zcool, FB_WHITE,       "you can open a github issue."),
        T(&font_zcool, FB_WHITE,       "Attach the info about what triggered the panic,"),
        T(&font_zcool, FB_WHITE,       "and the panic reason message."),
        T(&font_zcool, FB_TRANSPARENT, "LET THE HAMSTERS GO FREE"),
        T(&font_zcool, TEXT_COLOR,     "GitHub repository URL:"),
        T(&font_zcool, FB_WHITE,       "https://github.com/Maqi-x/snake-os-pro-max")
    };

    for (u32 i = 0; i < len(wdid); ++i) {
        text_render(fb, &wdid[i], point(WDID_X, WDID_BASE_Y + i * 40));
    }

    halt();
}
