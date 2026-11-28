# roomba

todo
- handroll rtt implementation for lols
- get async stuff working
- try(?) to get std module working(?????!)
- figure out interrupts

first non-slopped embedded project yay!
- cmake file (toolchain-arm-none-eabi.cmake) is used by cmake to know where compiler, linker, etc. are to shell out to [source](https://github.com/greatscottgadgets/hackrf/blob/main/firmware/toolchain-arm-cortex-m.cmake)
- cpu flags [source](https://github.com/embedded-office/cmake-scripts/blob/main/toolchain-gcc_cortex-m33.cmake), to get them yourself i think(?) you'd cross reference the m33 specs against [this](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html)
- various vendored stuff
    - nrfx
        - startup asm -- sets up memory... stuff idk (zeroes bss and initializes statics i think?)
        - system C -- chip-specific things like errata
        - linker script -- scripts the linker ig
    - cmsis 
        - core_cm33.h -- cpu info

clawd used to
- find references because i am an idiot who has no idea where to even start
- set up submodules because... cmon man theyre submodules no one likes submodules

thanks
- clawd's terrible code for convincing me to not slop something
- [vinayak](https://github.com/vinayak-vikram) for reference code