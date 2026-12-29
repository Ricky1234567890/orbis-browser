#include <cstdio>
#include <orbis/libkernel.h>

// Diagnostic build: isolates package/executable startup from the browser UI,
// framebuffer renderer, and DualShock controller code.
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("ORBIS BROWSER BOOT TEST: main() reached successfully.\n");

    // Keep the title running so the PS4 does not immediately close it.
    for (;;) {
        sceKernelUsleep(1000000);
    }
    return 0;
}
