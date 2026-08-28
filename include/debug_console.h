#pragma once
#ifdef CREDKEY_DEBUG
#include <cstddef>
class App;
class DebugConsole { public: explicit DebugConsole(App& app); void begin(); void poll(); private: void execute(char* line); void status(); void vaultInfo(); void corrupt(const char* argument); App& app_; char line_[96]={}; std::size_t length_=0; };
#endif
