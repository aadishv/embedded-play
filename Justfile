build: deps
    cmake -G Ninja --toolchain cmake/arm-none-eabi.cmake -B build && \
    ninja -C build
run: build
    ../../work/onabox/bench run --no-defmt build/roomba_nrf
deps:
    git submodule update --init --recursive