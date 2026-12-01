#pragma once

#include <stdbool.h>

#include "player.h"

/* Exact lowercase commands only. Failure leaves *event untouched.
 * Both arguments must be non-NULL.
 */
bool console_parse_command(const char *line, player_event_t *event);

/* FreeRTOS task entry. task_arg is the shared QueueHandle_t, passed by value. */
void console_task(void *task_arg);
