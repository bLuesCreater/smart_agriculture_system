################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/Bsp/lora/driver/llcc68.c \
../User/Bsp/lora/driver/llcc68_driver_version.c \
../User/Bsp/lora/driver/llcc68_hal.c 

OBJS += \
./User/Bsp/lora/driver/llcc68.o \
./User/Bsp/lora/driver/llcc68_driver_version.o \
./User/Bsp/lora/driver/llcc68_hal.o 

C_DEPS += \
./User/Bsp/lora/driver/llcc68.d \
./User/Bsp/lora/driver/llcc68_driver_version.d \
./User/Bsp/lora/driver/llcc68_hal.d 


# Each subdirectory must supply rules for building sources it contributes
User/Bsp/lora/driver/%.o User/Bsp/lora/driver/%.su User/Bsp/lora/driver/%.cyclo: ../User/Bsp/lora/driver/%.c User/Bsp/lora/driver/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../User/App -I../User/App/demo -I../User/App/it -I../User/App/main -I../User/App/protocol -I../User/Bsp -I../User/Bsp/beep -I../User/Bsp/debug -I../User/Bsp/delay -I../User/Bsp/dma -I../User/Bsp/led -I../User/Bsp/light_sensor -I../User/Bsp/lora -I../User/Bsp/lora/driver -I../User/Bsp/sw -I../User/Common -I../User/Common/log -I../User/Components -I../User/Components/dht22 -I../User/Components/jw01_co2 -I../User/Components/oled -I../User/Components/oled/font -I../User/Components/oled/font/size8 -I../User/Components/oled/font/size12 -I../User/Components/oled/font/size16 -I../User/Components/oled/font/size24 -I../User/Components/oled/font/size32 -I../User/Components/oled/font/size40 -I../User/Components/oled/font/size48 -I../User/Components/oled/font/size64 -I../User/Components/oled/image -I../User/Components/soil -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -finput-charset=GBK -fexec-charset=GBK -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-User-2f-Bsp-2f-lora-2f-driver

clean-User-2f-Bsp-2f-lora-2f-driver:
	-$(RM) ./User/Bsp/lora/driver/llcc68.cyclo ./User/Bsp/lora/driver/llcc68.d ./User/Bsp/lora/driver/llcc68.o ./User/Bsp/lora/driver/llcc68.su ./User/Bsp/lora/driver/llcc68_driver_version.cyclo ./User/Bsp/lora/driver/llcc68_driver_version.d ./User/Bsp/lora/driver/llcc68_driver_version.o ./User/Bsp/lora/driver/llcc68_driver_version.su ./User/Bsp/lora/driver/llcc68_hal.cyclo ./User/Bsp/lora/driver/llcc68_hal.d ./User/Bsp/lora/driver/llcc68_hal.o ./User/Bsp/lora/driver/llcc68_hal.su

.PHONY: clean-User-2f-Bsp-2f-lora-2f-driver

