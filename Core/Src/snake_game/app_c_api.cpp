#include "snake_game/app.hpp"
#include "snake_game/app_c_api.h"

extern "C" {

static App g_app;

void app_init() {
  g_app.init();
}

void app_run() {
  g_app.run();
}

} // extern "C"
