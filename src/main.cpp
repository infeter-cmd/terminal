#include "terminal.h"

int main([[maybe_unused]] int argc, [[maybe_unused]] char* argv) {
    til::Terminal terminal{new til::Directory("")};
    terminal.run();
    return 0;
}