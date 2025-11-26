#include "ad_controller.hpp"
#include <string.h>

// Maximum buffer size for strings (company names and messages)
#define STRING_BUFFER_SIZE 40

// ==================== CONSTRUCTOR ====================
AdController::AdController(hd44780& lcd, AdvertiserManager& adv_mgr) 
    : lcd_display(lcd), 
      advertiser_manager(adv_mgr),
      current_state(SELECT_ADVERTISER),
      state_start_time(0),
      current_advertiser(nullptr),
      current_message(nullptr) {
}

// ==================== PROGMEM STRING HELPER ====================
void AdController::copy_string_from_progmem(const char* progmem_str, char* buffer, uint8_t buffer_size) {
    /*
     * Copy string from program memory (PROGMEM) to RAM
     * This is necessary because LCD driver expects strings in RAM
     */
    
    uint8_t i = 0;
    char c;
    
    // Read characters one by one from program memory
    while (i < (buffer_size - 1)) {
        c = pgm_read_byte(&progmem_str[i]);
        if (c == '\0') break;
        buffer[i] = c;
        i++;
    }
    
    // Null-terminate the string
    buffer[i] = '\0';
}

// ==================== STATE MACHINE UPDATE ====================
void AdController::update() {
    /*
     * State machine for ad display:
     * 
     * SELECT_ADVERTISER -> Choose next advertiser based on weighted probability
     *                   -> Transition to SHOW_COMPANY_NAME
     * 
     * SHOW_COMPANY_NAME -> Display company name for 5 seconds
     *                   -> Transition to SHOW_AD_MESSAGE after timeout
     * 
     * SHOW_AD_MESSAGE -> Display ad message for 10 seconds
     *                 -> Transition to SELECT_ADVERTISER after timeout
     */
    
    millis_t current_time = millis_get();
    char buffer[STRING_BUFFER_SIZE];
    
    switch (current_state) {
        
        case SELECT_ADVERTISER:
            /*
             * Select the next advertiser using weighted random selection
             * based on how much each company has paid
             */
            current_advertiser = advertiser_manager.select_next_advertiser();
            
            // Transition to showing company name
            current_state = SHOW_COMPANY_NAME;
            state_start_time = current_time;
            break;
            
        case SHOW_COMPANY_NAME:
            /*
             * Display the company name on the LCD screen
             * Wait for 5 seconds before transitioning
             */
            
            // Check if we just entered this state
            if (state_start_time == current_time || 
                (current_time - state_start_time) == 0) {
                
                // Copy company name from PROGMEM to RAM buffer
                copy_string_from_progmem(current_advertiser->company_name, 
                                        buffer, 
                                        STRING_BUFFER_SIZE);
                
                // Display company name on LCD
                lcd_display.write_text(buffer);
            }
            
            // Check if 5 seconds have elapsed
            if ((current_time - state_start_time) >= COMPANY_NAME_DURATION_MS) {
                // Get the next ad message for this advertiser
                current_message = advertiser_manager.get_and_rotate_message(current_advertiser);
                
                // Transition to showing ad message
                current_state = SHOW_AD_MESSAGE;
                state_start_time = current_time;
            }
            break;
            
        case SHOW_AD_MESSAGE:
            /*
             * Display the ad message on the LCD screen
             * Message may be plain or blinking based on advertiser preference
             * Wait for 10 seconds before transitioning
             */
            
            // Check if we just entered this state
            if (state_start_time == current_time || 
                (current_time - state_start_time) == 0) {
                
                // Copy message text from PROGMEM to RAM buffer
                copy_string_from_progmem(current_message->text, 
                                        buffer, 
                                        STRING_BUFFER_SIZE);
                
                // Display message based on type (PLAIN or BLINK)
                if (current_message->type == BLINK) {
                    lcd_display.blink_text(buffer);
                } else {
                    lcd_display.write_text(buffer);
                }
            }
            
            // Check if 10 seconds have elapsed
            if ((current_time - state_start_time) >= AD_MESSAGE_DURATION_MS) {
                // Transition back to selecting next advertiser
                current_state = SELECT_ADVERTISER;
                state_start_time = current_time;
            }
            break;
    }
}