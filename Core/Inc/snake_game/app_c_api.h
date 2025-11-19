/**
 * @file snake_game/app_c_api.h
 * @brief C API wrapper for the C++ application
 */

#pragma once
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the application
 * Must be called before using app_run().
 */
void app_init();

/**
 * @brief Run one iteration of the FSM
 * This function should be called periodically (e.g., in the main loop)
 * to process button inputs, update the display, and handle state transitions.
 */
void app_run();

#ifdef __cplusplus
}
#endif
