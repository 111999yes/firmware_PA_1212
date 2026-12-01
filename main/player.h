#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PLAYER_STATE_READY = 0,
    PLAYER_STATE_PLAYING,
    PLAYER_STATE_PAUSED,
} player_state_t;

/* Queue items are copied by value; no pointers to console input buffers. */
typedef enum {
    PLAYER_EVENT_PLAY = 0,
    PLAYER_EVENT_PAUSE,
    PLAYER_EVENT_RESUME,
    PLAYER_EVENT_STOP,
} player_event_t;

/* Owned exclusively by player_task. next_frame is the next UNPLAYED frame. */
typedef struct {
    player_state_t state;
    uint32_t next_frame;
} player_context_t;

const char *player_state_name(player_state_t state);

/* TODO 1 contract: true iff the event caused a valid state transition.
 * Invalid events return false and leave the entire context untouched.
 * Called only by player_task; this function does no I/O or waiting.
 */
bool player_handle_event(player_context_t *player, player_event_t event);

/* FreeRTOS task entry. task_arg is the shared QueueHandle_t, passed by value. */
void player_task(void *task_arg);
