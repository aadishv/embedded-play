build: deps
    cmake -G Ninja --toolchain cmake/arm-none-eabi.cmake -B build && \
    ninja -C build
run:
    ../../work/onabox/bench run build/roomba_nrf
deps:
    git submodule update --init --recursive