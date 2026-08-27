#include <Arduino.h>
#include <M5Cardputer.h>

#include "app.h"

namespace {

App app;

}  // namespace

void setup() {
    auto config = M5.config();
    M5Cardputer.begin(config, true);
    app.begin();
}

void loop() {
    app.update();
    delay(10);
}
