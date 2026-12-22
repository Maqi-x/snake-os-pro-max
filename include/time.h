#pragma once

#include <defs.h>

typedef u32 duration_t;
#define SECOND ((duration_t)1000)

void init_timer();

duration_t uptime_ms();
void sleep(duration_t dur);
