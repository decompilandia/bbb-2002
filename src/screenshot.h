/* ===== src/screenshot.h ===== */
#ifndef BBB_SCREENSHOT_H
#define BBB_SCREENSHOT_H

#include <stdbool.h>
#include <stdint.h>

#include "window.h"

#define SCREENSHOT_DEFAULT_DIR ""
#define SCREENSHOT_FILENAME_FORMAT "bbb_day%03d_tick%06d.ppm"

bool screenshot_init(const char *directory);
void screenshot_set_directory(const char *directory);
const char *screenshot_get_directory(void);
const char *screenshot_last_path(void);

bool screenshot_capture(int day, int tick);
bool screenshot_capture_frame(int day, int tick);
bool screenshot_capture_ppm(int day, int tick);
bool screenshot_take(int day, int tick);
bool screenshot_save(int day, int tick);
bool screenshot_save_ppm(int day, int tick);
bool screenshot_dump(int day, int tick);
bool screenshot_snapshot(int day, int tick);
bool screenshot_ppm(int day, int tick);
bool screenshot(int day, int tick);

bool screenshot_capture_to(const char *directory, int day, int tick);
bool screenshot_capture_path(const char *path);

#endif /* BBB_SCREENSHOT_H */

