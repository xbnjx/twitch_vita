/* Twitch Vita — Arabic/Urdu contextual shaping and visual RTL reordering
 * for FreeType / vita2d_font rendering. */
#ifndef VT_TEXT_SHAPE_H
#define VT_TEXT_SHAPE_H

#include <stddef.h>

/* Shapes and visually reorders UTF-8 text if it contains Arabic/Urdu script.
 * Returns `src` directly when no RTL shaping is needed; otherwise writes into
 * `dst` (up to `dst_cap` bytes) and returns `dst`. */
const char *vt_text_shape_utf8(const char *src, char *dst, size_t dst_cap);

#endif
