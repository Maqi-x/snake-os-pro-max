#include <defs.h>
#include <halt.h>
#include <fb.h>

#define BG_COLOR color(1, 18, 1)
#define MAX_SEGMENTS 512

// TODO: dynamic grid size
#define GRID_WIDTH 30
#define GRID_HEIGHT 40
#define SEG_SIZE 35

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
} direction_t;

// We could just use `point_t`, but I think it's actually cleaner
// to have two separate types, since `point_t` represents a point
// on the screen and `segment_t` is a point on the game's grid
// also... `point_t` uses u32, which is just a WASTE OF RAM.
// See, the less RAM we use, the more RAM for AI! Sam Altman SHOULD be proud of me.
typedef struct {
    u8 x, y;
} segment_t;

typedef struct {
    segment_t body[MAX_SEGMENTS];
    u16 length;
    direction_t dir;
} snake_t;

typedef struct {
    segment_t seg;
    color_t color;
} food_t;

// TODO: draw circles instead of squares
void draw_snake(fb_t* fb, snake_t* snake) {
    for (u16 i = 0; i < snake->length; ++i) {
        rect_t seg = rect(
            snake->body[i].x * SEG_SIZE,
            snake->body[i].y * SEG_SIZE,
            SEG_SIZE, SEG_SIZE
        );

        fb_fill_rect(fb, seg, FB_GREEN);
    }
}

void snake_game(fb_t* fb) {
    fb_paint(fb, BG_COLOR);

    // for testing
    snake_t snake = {
        .body = {
            { 18, 1  },
            { 17, 1  }, { 16, 1  }, { 15, 1  }, { 14, 1  }, { 13, 1  }, { 12, 1  },
            { 12, 2  }, { 12, 3  }, { 12, 4  }, { 12, 5  },
            { 13, 5  }, { 14, 5  }, { 15, 5  }, { 16, 5  }, { 17, 5  },
            { 17, 6  }, { 17, 7  }, { 17, 8  }, { 17, 9  },
            { 16, 9  }, { 15, 9  }, { 14, 9  }, { 13, 9  },
            { 12, 9  }, { 11, 9  }, { 10, 9  },
            { 10, 10 }, { 10, 11 }, { 10, 12 }, { 10, 13 },
            { 11, 13 }, { 12, 13 }, { 13, 13 }, { 14, 13 }, { 15, 13 },
            { 15, 14 }, { 15, 15 }, { 15, 16 },
        },
        .length = 39,
        .dir = RIGHT,
    };

    draw_snake(fb, &snake);
    halt();
}
