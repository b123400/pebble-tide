#include <pebble.h>

// all in seconds
#define MIN_CYCLE_LENGTH 600
#define MAX_CYCLE_LENGTH 3600
#define MAX_CYCLE_OFFSET 600

#define SETTINGS_KEY 1

static const char *const FONT_KEYS[] = {
  FONT_KEY_BITHAM_42_BOLD,
  FONT_KEY_BITHAM_42_LIGHT,
  FONT_KEY_BITHAM_42_MEDIUM_NUMBERS,
  FONT_KEY_ROBOTO_BOLD_SUBSET_49,
  FONT_KEY_LECO_42_NUMBERS,
  FONT_KEY_GOTHIC_28_BOLD,
};
#define FONT_COUNT ((int)ARRAY_LENGTH(FONT_KEYS))

typedef struct {
  GColor background;
  GColor text;
  int font;
} Settings;

static Settings s_settings;
static Window *s_main_window;
static TextLayer *s_time_layer;

static int cycle_length;
static time_t cycle_started;
static int max_shift;

static void new_cycle(time_t start) {
  cycle_length = MIN_CYCLE_LENGTH + (rand() % (MAX_CYCLE_LENGTH - MIN_CYCLE_LENGTH));
  cycle_started = start;
  max_shift = rand() % MAX_CYCLE_OFFSET;
}

static void apply_settings(void) {
  if (s_settings.font < 0 || s_settings.font >= FONT_COUNT) s_settings.font = 0;
  GFont font = fonts_get_system_font(FONT_KEYS[s_settings.font]);

  window_set_background_color(s_main_window, s_settings.background);
  text_layer_set_text_color(s_time_layer, s_settings.text);
  text_layer_set_font(s_time_layer, font);

  // Fonts differ in height, so re-centre the layer vertically for the chosen one
  GRect bounds = layer_get_bounds(window_get_root_layer(s_main_window));
  GSize size = graphics_text_layout_get_content_size(
      "00:00", font, bounds, GTextOverflowModeWordWrap, GTextAlignmentCenter);
  // The extra 10px roughly cancels the blank space system fonts reserve above the glyphs
  layer_set_frame(text_layer_get_layer(s_time_layer),
                  GRect(0, (bounds.size.h - size.h) / 2 - 10, bounds.size.w, size.h + 10));
}

static void load_settings(void) {
  s_settings = (Settings){ .background = GColorWhite, .text = GColorBlack, .font = 0 };
  persist_read_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

static void inbox_received_handler(DictionaryIterator *iter, void *context) {
  Tuple *t;
  if ((t = dict_find(iter, MESSAGE_KEY_BackgroundColor))) s_settings.background = GColorFromHEX(t->value->int32);
  if ((t = dict_find(iter, MESSAGE_KEY_TextColor))) s_settings.text = GColorFromHEX(t->value->int32);
  // Clay sends select values as strings
  if ((t = dict_find(iter, MESSAGE_KEY_Font))) s_settings.font = atoi(t->value->cstring);
  persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
  apply_settings();
}

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_time_layer = text_layer_create(bounds);
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text(s_time_layer, "00:00");
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentCenter);
  layer_add_child(window_layer, text_layer_get_layer(s_time_layer));

  apply_settings();
}

static void main_window_unload(Window *window) {
  text_layer_destroy(s_time_layer);
}

static void update_time() {
  time_t now = time(NULL);

  int time_passed = now - cycle_started;
  if (time_passed >= cycle_length) {
    new_cycle(now);
    time_passed = 0;
  }
  // Shift the real time by up to max_shift seconds, following one sine wave per cycle
  int offset = sin_lookup(TRIG_MAX_ANGLE * time_passed / cycle_length) * max_shift / TRIG_MAX_RATIO;
  now += offset;

  struct tm *tick_time = localtime(&now);
  static char s_buffer[8];
  strftime(s_buffer, sizeof(s_buffer), clock_is_24h_style() ? "%H:%M" : "%I:%M", tick_time);
  text_layer_set_text(s_time_layer, s_buffer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

static void init() {
  time_t now = time(NULL);
  srand(now);
  // Start somewhere in the middle of a cycle, like the original
  new_cycle(now);
  cycle_started = now - (rand() % cycle_length);

  load_settings();
  app_message_register_inbox_received(inbox_received_handler);
  app_message_open(128, 0);

  s_main_window = window_create();
  window_set_window_handlers(s_main_window, (WindowHandlers) {
    .load = main_window_load,
    .unload = main_window_unload
  });
  window_stack_push(s_main_window, true);

  update_time();
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
}

static void deinit() {
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
