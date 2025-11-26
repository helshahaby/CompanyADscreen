//state machine
#ifndef AD_CONTROLLER_HPP_
#define AD_CONTROLLER_HPP_

#include "lcd_driver.hpp"
#include "advertiser.hpp"
#include "millis.h"

/**
 * @brief Time in milliseconds to display company name
 */
#define COMPANY_NAME_DURATION_MS 5000

/**
 * @brief Time in milliseconds to display ad message
 */
#define AD_MESSAGE_DURATION_MS 10000

/**
 * @brief States for the ad display state machine
 */
enum AdState {
    SELECT_ADVERTISER,      // Choose next advertiser
    SHOW_COMPANY_NAME,      // Display company name for 5 seconds
    SHOW_AD_MESSAGE         // Display ad message for 10 seconds
};

/**
 * @brief Controller class that manages the ad display cycle
 */
class AdController {
public:
    /**
     * @brief Constructor - initializes the controller
     * @param lcd Reference to LCD driver
     * @param adv_mgr Reference to advertiser manager
     */
    AdController(hd44780& lcd, AdvertiserManager& adv_mgr);

    /**
     * @brief Main update function - call this in main loop
     *        Implements the state machine for ad display
     */
    void update();

private:
    hd44780& lcd_display;                   // Reference to LCD driver
    AdvertiserManager& advertiser_manager;   // Reference to advertiser manager
    
    AdState current_state;                  // Current state in state machine
    millis_t state_start_time;              // Timestamp when current state started
    
    Advertiser* current_advertiser;         // Currently selected advertiser
    AdMessage* current_message;             // Current message to display
    
    /**
     * @brief Helper function to copy string from PROGMEM to RAM buffer
     * @param progmem_str Pointer to string in program memory
     * @param buffer RAM buffer to copy to
     * @param buffer_size Size of RAM buffer
     */
    void copy_string_from_progmem(const char* progmem_str, char* buffer, uint8_t buffer_size);
};

#endif