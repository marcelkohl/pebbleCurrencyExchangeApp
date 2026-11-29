#include "simply_window_stack.h"

#include "simply_window.h"
#include "simply_menu.h"
#include "simply_stage.h"
#include "simply_ui.h"
#include "simply_msg.h"

#include "simply.h"

#include "util/math.h"
#include "util/none.h"
#include "util/platform.h"
#include "util/sdk.h"

#include <pebble.h>

#include <string.h>

#define SLIDE_DURATION_MS 280

static bool s_slide_hold = false;
static GBitmap *s_slide_shot = NULL;
static Layer *s_slide_overlay = NULL;
static Animation *s_slide_anim = NULL;
static Window *s_slide_window = NULL;
static int16_t s_slide_width = 0;
static int16_t s_slide_height = 0;
static bool s_slide_from_top = true;

static void slide_overlay_update(Layer *layer, GContext *ctx);
static void slide_anim_update(Animation *animation, const AnimationProgress progress);
static void slide_stopped(Animation *animation, bool finished, void *context);

static const AnimationImplementation s_slide_impl = {
  .update = slide_anim_update,
};

static void copy_frame(GBitmap *dst, GBitmap *src) {
  GSize size = gbitmap_get_bounds(src).size;
  uint16_t src_row = gbitmap_get_bytes_per_row(src);
  uint16_t dst_row = gbitmap_get_bytes_per_row(dst);
  if (src_row && dst_row) {
    uint16_t width = src_row < dst_row ? src_row : dst_row;
    uint8_t *src_pixels = gbitmap_get_data(src);
    uint8_t *dst_pixels = gbitmap_get_data(dst);
    for (int16_t y = 0; y < size.h; y++) {
      memcpy(dst_pixels + (uint32_t)y * dst_row, src_pixels + (uint32_t)y * src_row, width);
    }
    return;
  }

  for (int16_t y = 0; y < size.h; y++) {
    GBitmapDataRowInfo src_info = gbitmap_get_data_row_info(src, y);
    GBitmapDataRowInfo dst_info = gbitmap_get_data_row_info(dst, y);
    if (src_info.max_x < src_info.min_x) {
      continue;
    }
    uint16_t width = (uint16_t)(src_info.max_x - src_info.min_x + 1);
    memcpy(dst_info.data + src_info.min_x, src_info.data + src_info.min_x, width);
  }
}

void simply_slide_note_frame(GContext *ctx) {
  if (s_slide_hold) {
    return;
  }
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    return;
  }
  GSize size = gbitmap_get_bounds(fb).size;
  GBitmapFormat format = gbitmap_get_format(fb);
  GSize shot_size = s_slide_shot ? gbitmap_get_bounds(s_slide_shot).size : GSizeZero;
  if (!s_slide_shot || shot_size.w != size.w || shot_size.h != size.h ||
      gbitmap_get_format(s_slide_shot) != format) {
    if (s_slide_shot) {
      gbitmap_destroy(s_slide_shot);
    }
    s_slide_shot = gbitmap_create_blank(size, format);
  }
  if (s_slide_shot) {
    copy_frame(s_slide_shot, fb);
    s_slide_width = size.w;
    s_slide_height = size.h;
  }
  graphics_release_frame_buffer(ctx, fb);
}

bool simply_slide_holding(void) {
  return s_slide_hold;
}

static void slide_overlay_update(Layer *layer, GContext *ctx) {
  if (!s_slide_shot) {
    return;
  }
  GRect frame = layer_get_frame(layer);
  GRect dest = gbitmap_get_bounds(s_slide_shot);
  dest.origin.x = -frame.origin.x;
  dest.origin.y = -frame.origin.y;
  graphics_context_set_compositing_mode(ctx, GCompOpAssign);
  graphics_draw_bitmap_in_rect(ctx, s_slide_shot, dest);
}

static void slide_anim_update(Animation *animation, const AnimationProgress progress) {
  if (!s_slide_overlay || s_slide_height <= 0) {
    return;
  }
  int16_t shown = (int16_t)((int32_t)s_slide_height * (int32_t)progress / ANIMATION_NORMALIZED_MAX);
  int16_t old_span = s_slide_height - shown;
  if (old_span < 0) {
    old_span = 0;
  }
  GRect frame = { .size = { s_slide_width, old_span > 0 ? old_span : 1 } };
  if (s_slide_from_top) {
    frame.origin.y = shown;
  }
  layer_set_frame(s_slide_overlay, frame);
  layer_set_bounds(s_slide_overlay, GRect(0, 0, frame.size.w, frame.size.h));
}

static void slide_stopped(Animation *animation, bool finished, void *context) {
  Layer *overlay = s_slide_overlay;
  Animation *anim = s_slide_anim;
  Window *window = s_slide_window;
  s_slide_overlay = NULL;
  s_slide_anim = NULL;
  s_slide_window = NULL;
  s_slide_hold = false;
  if (overlay) {
    layer_destroy(overlay);
  }
  if (window && window_stack_contains_window(window)) {
    SimplyWindow *simply_window = window_get_user_data(window);
    if (simply_window && simply_window->snapshot_layer) {
      layer_mark_dirty(simply_window->snapshot_layer);
    }
  }
  if (anim) {
    animation_destroy(anim);
  }
}

static bool simply_slide_begin(void) {
  if (s_slide_anim) {
    animation_unschedule(s_slide_anim);
    return false;
  }
  if (!s_slide_shot || s_slide_height <= 0) {
    return false;
  }
  s_slide_hold = true;
  return true;
}

static void simply_slide_drop(void) {
  s_slide_hold = false;
}

static void simply_slide_play(Window *window, bool from_top) {
  if (!window || !s_slide_hold) {
    s_slide_hold = false;
    return;
  }
  Layer *root = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(root);
  s_slide_from_top = from_top;
  s_slide_width = bounds.size.w;
  s_slide_height = bounds.size.h;
  s_slide_window = window;
  s_slide_overlay = layer_create(bounds);
  layer_set_update_proc(s_slide_overlay, slide_overlay_update);
  layer_add_child(root, s_slide_overlay);

  s_slide_anim = animation_create();
  if (!s_slide_anim) {
    layer_destroy(s_slide_overlay);
    s_slide_overlay = NULL;
    s_slide_hold = false;
    return;
  }
  animation_set_duration(s_slide_anim, SLIDE_DURATION_MS);
  animation_set_curve(s_slide_anim, AnimationCurveEaseOut);
  animation_set_implementation(s_slide_anim, &s_slide_impl);
  animation_set_handlers(s_slide_anim, (AnimationHandlers) { .stopped = slide_stopped }, NULL);
  animation_schedule(s_slide_anim);
}

typedef enum WindowType WindowType;

enum WindowType {
  WindowTypeWindow = 0,
  WindowTypeMenu,
  WindowTypeCard,
  WindowTypeWindow2,
  WindowTypeLast,
};

typedef struct WindowShowPacket WindowShowPacket;

struct __attribute__((__packed__)) WindowShowPacket {
  Packet packet;
  WindowType type:8;
  bool pushing;
};

typedef struct WindowSignalPacket WindowSignalPacket;

struct __attribute__((__packed__)) WindowSignalPacket {
  Packet packet;
  uint32_t id;
};

typedef WindowSignalPacket WindowHidePacket;

typedef WindowHidePacket WindowEventPacket;

typedef WindowEventPacket WindowShowEventPacket;

typedef WindowEventPacket WindowHideEventPacket;

static bool s_broadcast_window = true;

static bool send_window(SimplyMsg *self, Command type, uint32_t id) {
  if (!s_broadcast_window) {
    return false;
  }
  WindowEventPacket packet = {
    .packet.type = type,
    .packet.length = sizeof(packet),
    .id = id,
  };
  return simply_msg_send_packet(&packet.packet);
}

static bool send_window_show(SimplyMsg *self, uint32_t id) {
  return send_window(self, CommandWindowShowEvent, id);
}

static bool send_window_hide(SimplyMsg *self, uint32_t id) {
  return send_window(self, CommandWindowHideEvent, id);
}

bool simply_window_stack_set_broadcast(bool broadcast) {
  bool was_broadcast = s_broadcast_window;
  s_broadcast_window = broadcast;
  return was_broadcast;
}

SimplyWindow *simply_window_stack_get_top_window(Simply *simply) {
  Window *base_window = window_stack_get_top_window();
  if (!base_window) {
    return NULL;
  }
  SimplyWindow *window = window_get_user_data(base_window);
  if (!window || (void*) window == simply->splash) {
    return NULL;
  }
  return window;
}

#ifdef PBL_SDK_3
static bool is_menu_window(Simply *simply, SimplyWindow *window) {
  return simply->menu && window == &simply->menu->window;
}

// Splash and the updating screen are the same stage window. Once the records
// list is showing, nothing may stay underneath it, or Back reveals them.
static void retain_only_window(Simply *simply, Window *keep) {
  if (!keep) {
    return;
  }
  SimplyWindow *owners[4] = {
    simply->stage ? &simply->stage->window : NULL,
    simply->menu ? &simply->menu->window : NULL,
    simply->ui ? &simply->ui->window : NULL,
    simply->stage2 ? &simply->stage2->window : NULL,
  };
  for (unsigned i = 0; i < 4; ++i) {
    Window *candidate = owners[i] ? owners[i]->window : NULL;
    if (candidate && candidate != keep && window_stack_contains_window(candidate)) {
      window_stack_remove(candidate, false);
    }
  }
}

static void menu_is_root(Simply *simply, SimplyWindow *window) {
  if (!is_menu_window(simply, window) || !window->window) {
    return;
  }
  if (window_stack_get_top_window() != window->window) {
    return;
  }
  retain_only_window(simply, window->window);
}

static void show_window_sdk_3(SimplyWindowStack *self, SimplyWindow *window, bool is_push) {
  const bool effects = (self->simply->splash == NULL);

  if (!effects) {
    self->is_showing = true;
    window_stack_pop_all(false);
    self->is_showing = false;
  }

  Window *prev_window = window_stack_get_top_window();

  simply_window_preload(window);

  // Up enters from the top. Down enters from the bottom. The native stack only slides sideways.
  bool vertical = false;
  if (effects && prev_window && window->window && window->window != prev_window) {
    vertical = simply_slide_begin();
  }
  const bool native_slide = effects && !vertical;

  if (!window->window || window->window == prev_window) {
    if (vertical) {
      simply_slide_drop();
    }
    menu_is_root(self->simply, window);
    return;
  }

  // Already on the stack: uncover it, then let it rise from the bottom.
  if (!is_push && window_stack_contains_window(window->window)) {
    while (window_stack_get_top_window() &&
           window_stack_get_top_window() != window->window) {
      Window *top = window_stack_get_top_window();
      window_stack_pop(native_slide);
      if (window_stack_get_top_window() == top) {
        break;
      }
    }
    menu_is_root(self->simply, window);
    if (vertical) {
      simply_slide_play(window->window, false);
    }
    return;
  }

  if (window_stack_contains_window(window->window)) {
    // Unload destroys this singleton. Recreate it before pushing again.
    window_stack_remove(window->window, false);
    prev_window = window_stack_get_top_window();
    simply_window_preload(window);
  }

  if (!window->window) {
    if (vertical) {
      simply_slide_drop();
    }
    return;
  }

  window_stack_push(window->window, native_slide);

  if (!is_push && prev_window && prev_window != window->window) {
    window_stack_remove(prev_window, false);
  }

  menu_is_root(self->simply, window);

  if (vertical) {
    simply_slide_play(window->window, is_push);
  }
}
#endif

#ifdef PBL_SDK_2
static void show_window_sdk_2(SimplyWindowStack *self, SimplyWindow *window, bool is_push) {
  const bool animated = (self->simply->splash == NULL);

  self->is_showing = true;
  window_stack_pop_all(!is_push);
  self->is_showing = false;

  if (is_push) {
    window_stack_push(self->pusher, false);
  }

  simply_window_preload(window);
  window_stack_push(window->window, animated);

  if (is_push) {
    window_stack_remove(self->pusher, false);
  }
}
#endif

void simply_window_stack_show(SimplyWindowStack *self, SimplyWindow *window, bool is_push) {
  IF_SDK_3_ELSE(show_window_sdk_3, show_window_sdk_2)(self, window, is_push);
}

void simply_window_stack_pop(SimplyWindowStack *self, SimplyWindow *window) {
  self->is_hiding = true;
  if (window->window == window_stack_get_top_window()) {
    bool animated = true;
    window_stack_pop(animated);
  }
  self->is_hiding = false;
}

void simply_window_stack_back(SimplyWindowStack *self, SimplyWindow *window) {
  self->is_hiding = true;
  simply_window_stack_send_hide(self, window);
  self->is_hiding = false;
}

void simply_window_stack_send_show(SimplyWindowStack *self, SimplyWindow *window) {
  if (window->id && self->is_showing) {
    send_window_show(self->simply->msg, window->id);
  }
}

void simply_window_stack_send_hide(SimplyWindowStack *self, SimplyWindow *window) {
  if (window->id && !self->is_showing) {
    send_window_hide(self->simply->msg, window->id);
    IF_SDK_2_ELSE({
      if (!self->is_hiding) {
        window_stack_push(self->pusher, false);
      }
    }, NONE);
  }
}

static void handle_window_show_packet(Simply *simply, Packet *data) {
  WindowShowPacket *packet = (WindowShowPacket*) data;
  SimplyWindow *window = simply->windows[MIN(WindowTypeLast - 1, packet->type)];
  simply_window_stack_show(simply->window_stack, window, packet->pushing);
}

static void handle_window_hide_packet(Simply *simply, Packet *data) {
  WindowHidePacket *packet = (WindowHidePacket*) data;
  SimplyWindow *window = simply_window_stack_get_top_window(simply);
  if (!window) {
    return;
  }
  if (window->id == packet->id) {
    simply_window_stack_pop(simply->window_stack, window);
  }
}

bool simply_window_stack_handle_packet(Simply *simply, Packet *packet) {
  switch (packet->type) {
    case CommandWindowShow:
      handle_window_show_packet(simply, packet);
      return true;
    case CommandWindowHide:
      handle_window_hide_packet(simply, packet);
      return true;
  }
  return false;
}

SimplyWindowStack *simply_window_stack_create(Simply *simply) {
  SimplyWindowStack *self = malloc(sizeof(*self));
  *self = (SimplyWindowStack) { .simply = simply };

  IF_SDK_2_ELSE({
    self->pusher = window_create();
  }, NONE);

  return self;
}

void simply_window_stack_destroy(SimplyWindowStack *self) {
  if (!self) {
    return;
  }

  IF_SDK_2_ELSE({
    window_destroy(self->pusher);
    self->pusher = NULL;
  }, NONE);

  free(self);
}
