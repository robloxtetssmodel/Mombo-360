// Milestone 001: 720p boot/input diagnostic for Xbox 360 RGH/JTAG.
// Original starter code only. No proprietary Mombo Combo Legacy content is included.

#include <stdbool.h>
#include <stdint.h>

#include "xsdk/gpu.h"
#include "xsdk/kernel.h"
#include "xsdk/log.h"
#include "xsdk/present.h"
#include "xsdk/splash.h"

enum {
    SPLASH_MS = 1200,
    BUFFER_COUNT = 2,
    SWAP_INTERVAL = 1,
    BEGIN_TIMEOUT_MS = 5000,
    CLEAR_ARGB = 0xFF24143A
};

static uint32_t colour_from_pad(const INPUT_GAMEPAD *pad)
{
    const uint32_t dim = 255u - pad->left_trigger;
    const uint32_t red = (uint32_t)(pad->thumb_lx + 32768) >> 8;
    const uint32_t green = (uint32_t)(pad->thumb_ry + 32768) >> 8;
    const uint32_t blue = pad->right_trigger;

    return 0xFF000000u
        | ((red * dim / 255u) << 16)
        | ((green * dim / 255u) << 8)
        | (blue * dim / 255u);
}

static void run_loop(uint32_t width, uint32_t height)
{
    uint32_t frame = 0;
    uint32_t last_input_result = ERROR_SUCCESS;

    xsdk_log_write("mombo_combo_legacy: controls: left stick/triggers change colour; Back exits");
    xsdk_log_write("mombo_combo_legacy: expected display 1280x720; actual %ux%u",
                   (unsigned)width, (unsigned)height);

    for (;;) {
        INPUT_STATE input = { 0 };
        const uint32_t input_result = XamInputGetState(0, 0, &input);

        if (input_result != last_input_result) {
            xsdk_log_write("mombo_combo_legacy: XamInputGetState = 0x%08X",
                           (unsigned)input_result);
            last_input_result = input_result;
        }

        if (input_result != ERROR_SUCCESS) {
            input = (INPUT_STATE){ 0 };
        }

        if ((input.gamepad.buttons & INPUT_GAMEPAD_BACK) != 0) {
            xsdk_log_write("mombo_combo_legacy: Back pressed; leaving");
            break;
        }

        const uint32_t colour = colour_from_pad(&input.gamepad);
        uint32_t address = 0;
        const NTSTATUS status = xsdk_present_begin(&address, BEGIN_TIMEOUT_MS);

        if (!NT_SUCCESS(status)) {
            xsdk_log_write("mombo_combo_legacy: xsdk_present_begin failed: 0x%08X",
                           (unsigned)status);
            break;
        }

        // This milestone validates display/present/input only.
        // Add a renderer in a later milestone using xsdk's triangle/cube samples.
        xsdk_gpu_resolve(address, width, height, colour);
        xsdk_present_end();

        if ((frame++ % 300u) == 0u) {
            xsdk_log_write("mombo_combo_legacy: running; frame=%u colour=%08X",
                           (unsigned)frame, (unsigned)colour);
        }
    }
}

int main(void)
{
    xsdk_log_write("mombo_combo_legacy: Milestone 001 boot");
    const NTSTATUS splash_status = xsdk_splash_show(SPLASH_MS);
    if (!NT_SUCCESS(splash_status)) {
        xsdk_log_write("mombo_combo_legacy: splash status=0x%08X",
                       (unsigned)splash_status);
    }

    NTSTATUS status = xsdk_gpu_open();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("mombo_combo_legacy: xsdk_gpu_open failed: 0x%08X",
                       (unsigned)status);
        return 1;
    }

    uint32_t width = 0;
    uint32_t height = 0;
    status = xsdk_present_open(XSDK_DISPLAY_720P, BUFFER_COUNT, SWAP_INTERVAL,
                               &width, &height);
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("mombo_combo_legacy: xsdk_present_open failed: 0x%08X",
                       (unsigned)status);
        (void)xsdk_gpu_close();
        return 2;
    }

    run_loop(width, height);

    xsdk_present_close();
    status = xsdk_gpu_close();
    if (!NT_SUCCESS(status)) {
        xsdk_log_write("mombo_combo_legacy: xsdk_gpu_close failed: 0x%08X",
                       (unsigned)status);
    }

    xsdk_log_write("mombo_combo_legacy: exit");
    return 0;
}
