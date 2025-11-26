#include "millis.h"
#include "lcd_driver.hpp"
#include "advertiser.hpp"
#include "ad_controller.hpp"

#include <avr/pgmspace.h>
#include <avr/interrupt.h>

/**
 * @brief Main program entry point
 * 
 * This program implements an advertisement display system that:
 * 1. Selects advertisers based on weighted probability (payment amount)
 * 2. Displays company name for 5 seconds
 * 3. Displays ad message for 10 seconds (plain or blinking)
 * 4. Rotates through each company's messages sequentially
 * 
 * The program uses a non-blocking state machine approach to ensure
 * ISRs can always be called (no blocking delays).
 */
int main(void) {
    // Initialize millisecond timer (required for timing functions)
    millis_init();
    
    // Enable global interrupts (required for timer ISR)
    sei();
    
    // Initialize LCD display driver (16x2 character LCD)
    hd44780 lcd;
    
    // Initialize advertiser manager (handles selection and rotation)
    AdvertiserManager adv_manager;
    
    // Initialize ad controller (state machine for display logic)
    AdController controller(lcd, adv_manager);
    
    // Main program loop - runs forever while powered on
    while(1) {
        /*
         * Update the ad controller state machine
         * This function is non-blocking and returns immediately
         * It internally tracks timing using millis_get()
         * 
         * The state machine handles:
         * - Selecting next advertiser based on weighted probability
         * - Displaying company name for 5 seconds
         * - Displaying ad message for 10 seconds
         * - Transitioning between states automatically
         */
        controller.update();
    }

    return 0;
}