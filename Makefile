# --- Windows-Compliant Bare-Metal Makefile ---

# Compiler and Utility Executables
CXX      = avr-g++
OBJCOPY  = avr-objcopy
AVRDUDE  = avrdude

# Hardware Specifications
MCU      = atmega328p
F_CPU    = 16000000UL
BAUD     = 115200

# Connection Configuration (Update COM3 to match your device manager port)
PORT     = COM3
PROGRAMMER = arduino

# Compilation Flags
CXXFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c++17 \
           -Iinclude -ffunction-sections -fdata-sections

LDFLAGS  = -mmcu=$(MCU) -Wl,--gc-sections

# Directory Mappings
SRC_DIR  = src
INC_DIR  = include
BUILD_DIR = build

# Automatically find all C++ source files inside the src directory
SRCS     = $(wildcard $(SRC_DIR)/*.cpp)
OBJS     = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRCS))

TARGET   = $(BUILD_DIR)/firmware

# --- Execution Targets ---

all: $(TARGET).hex

# 1. Step to extract hex file from the compiled elf binary (Restored Rule)
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@
	@echo "Hex file generated successfully: $@"

# 2. Link independent intermediate object files into final executable ELF binary format
$(TARGET).elf: $(OBJS)
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CXX) $(LDFLAGS) -o $@ $^
	@echo "Linking complete: $@"

# 3. Pattern rule to transform distinct .cpp files into object modules
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@if not exist $(BUILD_DIR) mkdir $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Upload the hex file directly onto the microcontroller chip over your serial port
flash: $(TARGET).hex
	$(AVRDUDE) -v -p $(MCU) -c $(PROGRAMMER) -P $(PORT) -b $(BAUD) -D -U flash:w:$<:i

# Delete compiled modules to force a clean reconstruction pass
clean:
	@if exist $(BUILD_DIR) rmdir /s /q $(BUILD_DIR)
	@echo "Build directories cleaned."

.PHONY: all flash clean
