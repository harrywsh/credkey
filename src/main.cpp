#include <Arduino.h>
#include <M5Cardputer.h>

#include "app.h"
#ifdef CREDKEY_DEBUG
#include "debug_console.h"
#endif

namespace {

App app;
#ifdef CREDKEY_DEBUG
DebugConsole debugConsole(app);
#endif

}  // namespace

void setup() {
    auto config = M5.config();
    M5Cardputer.begin(config, true);
    app.begin();
#ifdef CREDKEY_DEBUG
    debugConsole.begin();
#endif
}

void loop() {
    app.update();
#ifdef CREDKEY_DEBUG
    debugConsole.poll();
#endif
    delay(10);
}
