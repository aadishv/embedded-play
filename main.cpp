#include <cstdint>

int main() {
    *reinterpret_cast<volatile uint32_t*>(0x20040000) = 688;
}