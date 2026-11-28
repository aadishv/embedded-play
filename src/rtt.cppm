module;
#include "SEGGER_RTT.h"

export module rtt;

namespace rtt {
export void init() {
    SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0,
                              SEGGER_RTT_MODE_BLOCK_IF_FIFO_FULL);
}
} // namespace rtt

extern "C" {
int _write(int handle, const char *data, int size) {
    SEGGER_RTT_Write(0, data, size);

    return size;
}
}