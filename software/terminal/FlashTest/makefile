################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include User/Components/soil/subdir.mk
-include User/Components/oled/image/signature/subdir.mk
-include User/Components/oled/image/demo/subdir.mk
-include User/Components/oled/font/size8/subdir.mk
-include User/Components/oled/font/size16/subdir.mk
-include User/Components/oled/font/size12/subdir.mk
-include User/Components/oled/subdir.mk
-include User/Components/jw01_co2/subdir.mk
-include User/Components/dht22/subdir.mk
-include User/Common/log/subdir.mk
-include User/Bsp/sw/subdir.mk
-include User/Bsp/lora/driver/subdir.mk
-include User/Bsp/lora/subdir.mk
-include User/Bsp/light_sensor/subdir.mk
-include User/Bsp/led/subdir.mk
-include User/Bsp/dma/subdir.mk
-include User/Bsp/delay/subdir.mk
-include User/Bsp/debug/subdir.mk
-include User/Bsp/beep/subdir.mk
-include User/App/protocol/subdir.mk
-include User/App/main/subdir.mk
-include User/App/it/subdir.mk
-include User/App/demo/subdir.mk
-include Drivers/STM32F1xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := terminal
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
terminal.elf \

MAP_FILES += \
terminal.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
terminal.list \

OBJCOPY_HEX += \
terminal.hex \

OBJCOPY_BIN += \
terminal.bin \


# All Target
all: main-build

# Main-build Target
main-build: terminal.elf secondary-outputs

# Tool invocations
terminal.elf terminal.map: $(OBJS) $(USER_OBJS) /mnt/ERAZER/Project/smart_agriculture_system/software/terminal/STM32F103C8TX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "terminal.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m3 -T"/mnt/ERAZER/Project/smart_agriculture_system/software/terminal/STM32F103C8TX_FLASH.ld" --specs=nosys.specs -Wl,-Map="terminal.map" -Wl,--gc-sections -static -u _printf_float --specs=nano.specs -mfloat-abi=soft -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

terminal.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "terminal.list"
	@echo 'Finished building: $@'
	@echo ' '

terminal.hex: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O ihex $(EXECUTABLES) "terminal.hex"
	@echo 'Finished building: $@'
	@echo ' '

terminal.bin: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O binary $(EXECUTABLES) "terminal.bin"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) default.size.stdout terminal.bin terminal.elf terminal.hex terminal.list terminal.map
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_HEX) $(OBJCOPY_BIN)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
