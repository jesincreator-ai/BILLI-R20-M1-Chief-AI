#include "billi/manager/manager.hpp"
extern "C" void app_main() { static billi::chief::Manager manager; manager.tick(0); }
