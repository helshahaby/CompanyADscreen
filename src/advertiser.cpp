#include "advertiser.hpp"
#include "millis.h"

// ==================== LCG CONSTANTS ====================
// Standard LCG parameters (from Numerical Recipes)
#define LCG_A 1664525UL
#define LCG_C 1013904223UL
#define LCG_M 4294967296UL  // 2^32

// ==================== ADVERTISER DATA ====================
// Store all ad messages as constant strings
const char msg_coolcars_1[] PROGMEM = "Drive me crazy!";
const char msg_coolcars_2[] PROGMEM = "30-day moneyback guarantee";

const char msg_pie_1[] PROGMEM = "Making people float";
const char msg_pie_2[] PROGMEM = "They are hot and jammy";

const char msg_washo_1[] PROGMEM = "Clean customers happy customers";

const char msg_holy_1[] PROGMEM = "Free drinks included in menu";
const char msg_holy_2[] PROGMEM = "Burgermania! 2 for 59 SEK";
const char msg_holy_3[] PROGMEM = "Badabim... Bada BURGER!";

const char msg_gymbo_1[] PROGMEM = "No more excuses! Only GAINS!";
const char msg_gymbo_2[] PROGMEM = "Pro Gymbono - 14 days free";

const char name_coolcars[] PROGMEM = "CoolCars LLC";
const char name_pie[] PROGMEM = "Pie People";
const char name_washo[] PROGMEM = "Washomania";
const char name_holy[] PROGMEM = "Holy Burgers";
const char name_gymbo[] PROGMEM = "Gymbo James";

// ==================== CONSTRUCTOR ====================
AdvertiserManager::AdvertiserManager() {
    // Seed the random number generator with current time
    lcg_seed = millis_get();
    
    // Initialize all advertiser data
    init_advertisers();
    
    // Calculate total paid amount for weighted selection
    total_paid_amount = 0;
    for (uint8_t i = 0; i < NUM_ADVERTISERS; i++) {
        total_paid_amount += advertisers[i].paid_amount;
    }
}

// ==================== INITIALIZATION ====================
void AdvertiserManager::init_advertisers() {
    // CoolCars LLC - 5000 SEK
    advertisers[0].company_name = name_coolcars;
    advertisers[0].paid_amount = 5000;
    advertisers[0].message_count = 2;
    advertisers[0].current_message_index = 0;
    advertisers[0].messages[0] = {msg_coolcars_1, PLAIN};
    advertisers[0].messages[1] = {msg_coolcars_2, PLAIN};
    advertisers[0].messages[2] = {nullptr, PLAIN};

    // Pie People - 2500 SEK
    advertisers[1].company_name = name_pie;
    advertisers[1].paid_amount = 2500;
    advertisers[1].message_count = 2;
    advertisers[1].current_message_index = 0;
    advertisers[1].messages[0] = {msg_pie_1, BLINK};
    advertisers[1].messages[1] = {msg_pie_2, PLAIN};
    advertisers[1].messages[2] = {nullptr, PLAIN};

    // Washomania - 4900 SEK
    advertisers[2].company_name = name_washo;
    advertisers[2].paid_amount = 4900;
    advertisers[2].message_count = 1;
    advertisers[2].current_message_index = 0;
    advertisers[2].messages[0] = {msg_washo_1, BLINK};
    advertisers[2].messages[1] = {nullptr, PLAIN};
    advertisers[2].messages[2] = {nullptr, PLAIN};

    // Holy Burgers - 1750 SEK
    advertisers[3].company_name = name_holy;
    advertisers[3].paid_amount = 1750;
    advertisers[3].message_count = 3;
    advertisers[3].current_message_index = 0;
    advertisers[3].messages[0] = {msg_holy_1, PLAIN};
    advertisers[3].messages[1] = {msg_holy_2, BLINK};
    advertisers[3].messages[2] = {msg_holy_3, BLINK};

    // Gymbo James - 6700 SEK
    advertisers[4].company_name = name_gymbo;
    advertisers[4].paid_amount = 6700;
    advertisers[4].message_count = 2;
    advertisers[4].current_message_index = 0;
    advertisers[4].messages[0] = {msg_gymbo_1, BLINK};
    advertisers[4].messages[1] = {msg_gymbo_2, PLAIN};
    advertisers[4].messages[2] = {nullptr, PLAIN};
}

// ==================== RANDOM NUMBER GENERATOR ====================
uint32_t AdvertiserManager::lcg_random() {
    // Linear Congruential Generator: X(n+1) = (a * X(n) + c) mod m
    // Since m = 2^32, the modulo happens naturally with uint32_t overflow
    lcg_seed = (LCG_A * lcg_seed + LCG_C);
    return lcg_seed;
}

// ==================== ADVERTISER SELECTION ====================
Advertiser* AdvertiserManager::select_next_advertiser() {
    /*
     * Weighted random selection algorithm:
     * 1. Generate random number in range [0, total_paid_amount)
     * 2. Iterate through advertisers, subtracting their payment from random
     * 3. When random becomes negative, that advertiser is selected
     * 
     * Example with payments [5000, 2500, 4900, 1750, 6700]:
     * Total = 20850
     * Random = 7000
     * 7000 - 5000 = 2000 (positive, continue)
     * 2000 - 2500 = -500 (negative, select Pie People)
     */
    
    uint32_t random_value = lcg_random() % total_paid_amount;
    
    for (uint8_t i = 0; i < NUM_ADVERTISERS; i++) {
        if (random_value < advertisers[i].paid_amount) {
            return &advertisers[i];
        }
        random_value -= advertisers[i].paid_amount;
    }
    
    // Fallback (should never reach here)
    return &advertisers[0];
}

// ==================== MESSAGE ROTATION ====================
AdMessage* AdvertiserManager::get_and_rotate_message(Advertiser* advertiser) {
    /*
     * Get current message and advance index for next time
     * Each advertiser maintains its own message index independently
     * Index wraps around to 0 after reaching message_count
     */
    
    // Get current message
    AdMessage* current_msg = &advertiser->messages[advertiser->current_message_index];
    
    // Advance to next message (with wrap-around)
    advertiser->current_message_index++;
    if (advertiser->current_message_index >= advertiser->message_count) {
        advertiser->current_message_index = 0;
    }
    
    return current_msg;
}