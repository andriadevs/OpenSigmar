#include "Sigmar.h"
#ifdef SIGMAR_TI
#ifndef OPENSIGMAR_PLATFORM_TI_H
#define OPENSIGMAR_PLATFORM_TI_H

// Messy TI84+CE platform implementation, avert thyne eyes, garbage ahead

#define TILE_SIZE (24)
#define VERTICAL_OFFSET ((GFX_LCD_HEIGHT / 2) - (TILE_SIZE - (TILE_SIZE / 4)) * 11 / 2)
#define HORIZONTAL_OFFSET ((GFX_LCD_WIDTH / 2) - (TILE_SIZE / 2 * 11) / 2 - TILE_SIZE / 3)

#define CENTER_X (CENTER_TILE % BOARD_SIZE)
#define CENTER_Y (int) (CENTER_TILE / BOARD_SIZE)

#define DATA_FILE_HEADER "#!"

typedef struct Sigmar Sigmar; // Forward declaration.

typedef enum : char {
    KEY_EXIT,
    KEY_RESET,
    KEY_NE,
    KEY_E,
    KEY_SE,
    KEY_SW,
    KEY_W,
    KEY_NW,
    KEY_SELECT,
    KEY_HIGHLIGHT,
    KEY_LAST
} Key;

/*
 * Stores pre-calculated values for each tile.
 */
typedef struct TileInfo {
    unsigned short x, y; // Render coordinates of this tile.
    unsigned char visibility_frame; // Frame that tiles regain visibility when animating.
    char visible; // Visibility toggle used for animating.
    char highlighted; // Whether the marble on this tile should be highlighted.
    char free; // Whether the marble was free as of last check.
} TileInfo;

/*
 * Application state structure.
 */
typedef struct AppState {
    Sigmar *sigmar;
    TileInfo tile_info[BOARD_LENGTH];
    unsigned char redraw_queue[60]; // Array of tile indices that need to be redrawn.
    unsigned char redraw_queue_length; // Length of the redraw queue.
    char redraw_all; // Whether the entire screen should be redrawn instead of just queued indices.
    unsigned int animation_position;
    unsigned int last_board;
    char keystates[KEY_LAST];
    unsigned char prev_cursor_pos;
    unsigned char cursor_pos;
    unsigned char wins;
    char board_clear;
    char running;
} AppState;

extern const unsigned short keybinds[KEY_LAST];

extern const char boards[];

static AppState *app;

/*
 * Performs various setup processes and calculations before the game can start.
 */
int sigmar_Setup();

/*
 * Renders a single tile on the board, as well as the marble at that location if there is one.
 */
int sigmar_RenderTile(unsigned short x, unsigned short y, MarbleType type, MarbleState state, char hovered, char highlighted);

/*
 * Processes the next animation frame and increments the animation position counter.
 */
int sigmar_AnimationFrame();

/*
 * 
 */
int sigmar_Main();

/*
 * Called when a key press is detected.
 */
int sigmar_OnKeyPress(Key key);

/*
 * Called when a key release is detected.
 */
int sigmar_OnKeyRelease(Key key);

/*
 * Called when the board is reset.
 */
void sigmar_OnBoardReset();

/*
 * Called when the board is cleared.
 */
void sigmar_OnBoardClear();

#endif //OPENSIGMAR_PLATFORM_TI_H
#endif //SIGMAR_TI