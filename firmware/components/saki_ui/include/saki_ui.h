#ifndef SAKI_UI_H
#define SAKI_UI_H

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "saki_button_policy.h"
#include "saki_model.h"
#include "saki_ui_policy.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*saki_ui_button_fn)(saki_button_event_t event, void *context);

void saki_ui_set_button_callback(
    saki_ui_button_fn callback,
    void *context
);
esp_err_t saki_ui_notify_ble(
    saki_ui_ble_notice_t notice,
    uint32_t remaining_ms
);
esp_err_t saki_ui_start(const saki_state_snapshot_t *initial_state, bool demo_mode);
uint32_t saki_ui_stack_high_watermark_bytes(void);
esp_err_t saki_ui_submit(const saki_state_snapshot_t *snapshot);
esp_err_t saki_ui_submit_display(const saki_display_snapshot_t *display);
esp_err_t saki_ui_submit_tracked(
    const saki_state_snapshot_t *snapshot,
    bool *overwrote_pending
);

#ifdef __cplusplus
}
#endif

#endif
