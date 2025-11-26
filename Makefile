# ==================== PROJECT CONFIGURATION ====================
PROJECT = company_adscreen

MCU = atmega328p
F_CPU = 16000000UL

CC      = avr-gcc
CXX     = avr-g++
OBJCOPY = avr-objcopy
SIZE    = avr-size

# ==================== COMPILER FLAGS ====================
CXXFLAGS = -mmcu=$(MCU) \
           -DF_CPU=$(F_CPU) \
           -Os \
           -Wall \
           -Wextra \
           -std=c++11 \
           -fno-exceptions \
           -ffunction-sections \
           -fdata-sections \
           -Iinclude

CFLAGS = -mmcu=$(MCU) \
         -DF_CPU=$(F_CPU) \
         -Os \
         -Wall \
         -Wextra \
         -std=c99 \
         -ffunction-sections \
         -fdata-sections \
         -Iinclude

LDFLAGS = -mmcu=$(MCU) \
          -Wl,--gc-sections

# ==================== SOURCE FILES ====================
CPP_SOURCES = main.cpp \
              src/lcd_driver.cpp \
              src/advertiser.cpp \
              src/ad_controller.cpp \
              src/millis.cpp

OBJECTS = $(CPP_SOURCES:.cpp=.o)

# ==================== BUILD TARGETS ====================
all: $(PROJECT).hex
	@echo "Build complete!"
	@$(SIZE) -A $(PROJECT).elf

$(PROJECT).elf: $(OBJECTS)
	@echo "Linking..."
	$(CXX) $(LDFLAGS) -o $@ $^

$(PROJECT).hex: $(PROJECT).elf
	@echo "Creating hex file..."
	$(OBJCOPY) -O ihex -R .eeprom $< $@

%.o: %.cpp
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# ==================== UTILITY TARGETS ====================
clean:
	@echo "Cleaning..."
	rm -f $(OBJECTS) $(PROJECT).elf $(PROJECT).hex
	@echo "Clean complete!"

upload: $(PROJECT).hex
	avrdude -p $(MCU) -c arduino -P /dev/ttyUSB0 -b 115200 -U flash:w:$<

size: $(PROJECT).elf
	$(SIZE) -A $<

.PHONY: all clean upload size
