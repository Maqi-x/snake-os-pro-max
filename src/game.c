#include <defs.h>
#include <halt.h>
#include <time.h>
#include <ps2.h>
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

static direction_t opposite[] = {
    [UP] = DOWN,
    [DOWN] = UP,
    [LEFT] = RIGHT,
    [RIGHT] = LEFT
};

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

    struct {
        direction_t curr;
        direction_t prev;
    } dir;
} snake_t;

typedef struct {
    segment_t seg;
    color_t color;
} food_t;

typedef struct {
    snake_t snake;
} gamedata_t;

void handle_input(gamedata_t* game) {
    while (ps2_data_ready()) {
        ps2_scancode_t sc = ps2_scan();
        ps2_keycode_t kc = ps2_pressed(sc);
        if (!kc) continue;

        direction_t newdir;
        switch (kc) {
        case PS2_KC_W: case PS2_KC_UP:    newdir = UP;    break;
        case PS2_KC_A: case PS2_KC_LEFT:  newdir = LEFT;  break;
        case PS2_KC_S: case PS2_KC_DOWN:  newdir = DOWN;  break;
        case PS2_KC_D: case PS2_KC_RIGHT: newdir = RIGHT; break;
        }

        if (newdir != opposite[game->snake.dir.prev]) {
            game->snake.dir.curr = newdir;
        }
    }
}

rect_t segment(segment_t* seg) {
    return rect(
        seg->x * SEG_SIZE,
        seg->y * SEG_SIZE,
        SEG_SIZE,
        SEG_SIZE,
    );
}

void update_snake(fb_t* fb, gamedata_t* game) {
    segment_t tail = game->snake.body[game->snake.length - 1];
    for (u16 i = game->snake.length - 1; i > 0; i--)
        game->snake.body[i] = game->snake.body[i - 1];

    segment_t* head = &game->snake.body[0];

    game->snake.dir.prev = game->snake.dir.curr;
    switch (game->snake.dir.curr) {
    case UP:    head->y -= 1; break;
    case DOWN:  head->y += 1; break;
    case LEFT:  head->x -= 1; break;
    case RIGHT: head->x += 1; break;
    }

    if (head->x >= GRID_WIDTH || head->y >= GRID_HEIGHT) {
        // TODO: gameover
        halt();
    }

    // TODO: smooth movement
    fb_fill_rect(fb, segment(head),  FB_GREEN);
    fb_fill_rect(fb, segment(&tail), BG_COLOR);

    // TODO: check self collision
}

void draw_snake(fb_t* fb, gamedata_t* game) {
    fb_paint(fb, BG_COLOR); //< TODO: definitely remove this
    for (u16 i = 0; i < game->snake.length; ++i) {
        rect_t seg = segment(&game->snake.body[i]);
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
        .dir = { RIGHT, RIGHT },
    };

    gamedata_t game = {
        .snake = snake,
    };

    draw_snake(fb, &game);
    while (true) {
        handle_input(&game);
        update_snake(fb, &game);
        sleep(100);
    }
}
