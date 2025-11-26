//advertiser management
//Advertiser data structures and selection logic
#ifndef ADVERTISER_HPP_
#define ADVERTISER_HPP_

#include <avr/pgmspace.h>

/**
 * @brief Maximum number of ad messages any single advertiser can have
 */
#define MAX_MESSAGES 3

/**
 * @brief Total number of advertisers in the system
 */
#define NUM_ADVERTISERS 5

/**
 * @brief Enum to identify whether a message should blink or display plain
 */
enum MessageType {
    PLAIN = 0,
    BLINK = 1
};

/**
 * @brief Structure to hold a single advertisement message
 */
struct AdMessage {
    const char* text;           // Pointer to message text
    MessageType type;           // Display type (PLAIN or BLINK)
};

/**
 * @brief Structure to represent an advertiser with their ads
 */
struct Advertiser {
    const char* company_name;           // Company name
    uint16_t paid_amount;               // Amount paid in SEK
    AdMessage messages[MAX_MESSAGES];   // Array of ad messages
    uint8_t message_count;              // Actual number of messages
    uint8_t current_message_index;      // Current message index for rotation
};

/**
 * @brief Class to manage advertiser selection and ad rotation
 */
class AdvertiserManager {
public:
    /**
     * @brief Constructor - initializes all advertisers and selection logic
     */
    AdvertiserManager();

    /**
     * @brief Select the next advertiser using weighted random selection
     * @return Pointer to the selected advertiser
     */
    Advertiser* select_next_advertiser();

    /**
     * @brief Get the current ad message for a specific advertiser and advance to next
     * @param advertiser Pointer to the advertiser
     * @return Pointer to the current AdMessage
     */
    AdMessage* get_and_rotate_message(Advertiser* advertiser);

private:
    Advertiser advertisers[NUM_ADVERTISERS];    // Array of all advertisers
    uint32_t total_paid_amount;                 // Sum of all payments
    uint32_t lcg_seed;                          // Seed for random number generator

    /**
     * @brief Initialize all advertiser data
     */
    void init_advertisers();

    /**
     * @brief Linear Congruential Generator for pseudo-random numbers
     * @return Random number
     */
    uint32_t lcg_random();
};

#endif