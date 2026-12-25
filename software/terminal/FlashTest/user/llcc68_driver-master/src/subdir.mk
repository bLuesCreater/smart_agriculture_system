################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../user/llcc68_driver-master/src/llcc68.c \
../user/llcc68_driver-master/src/llcc68_driver_version.c 

OBJS += \
./user/llcc68_driver-master/src/llcc68.o \
./user/llcc68_driver-master/src/llcc68_driver_version.o 

C_DEPS += \
./user/llcc68_driver-master/src/llcc68.d \
./user/llcc68_driver-master/src/llcc68_driver_version.d 


# Each subdirectory must supply rules for building sources it contributes
user/llcc68_driver-master/src/%.o user/llcc68_driver-master/src/%.su user/llcc68_driver-master/src/%.cyclo: ../user/llcc68_driver-master/src/%.c user/llcc68_driver-master/src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../User/App -I../User/App/it -I../User/App/main -I../User/App/protocol -I../User/Bsp -I../User/Bsp/beep -I../User/Bsp/debug -I../User/Bsp/delay -I../User/Bsp/dma -I../User/Bsp/led -I../User/Bsp/light_sensor -I../User/Bsp/sw -I../User/Common -I../User/Common/log -I../User/Components -I../User/Components/dht22 -I../User/Components/jw01_co2 -I../User/Components/oled -I../User/Components/oled/font -I../User/Components/oled/font/size8 -I../User/Components/oled/font/size12 -I../User/Components/oled/font/size16 -I../User/Components/oled/font/size24 -I../User/Components/oled/font/size32 -I../User/Components/oled/font/size40 -I../User/Components/oled/font/size48 -I../User/Components/oled/font/size64 -I../User/Components/oled/image -I../User/Components/soil -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-user-2f-llcc68_driver-2d-master-2f-src

clean-user-2f-llcc68_driver-2d-master-2f-src:
	-$(RM) ./user/llcc68_driver-master/src/llcc68.cyclo ./user/llcc68_driver-master/src/llcc68.d ./user/llcc68_driver-master/src/llcc68.o ./user/llcc68_driver-master/src/llcc68.su ./user/llcc68_driver-master/src/llcc68_driver_version.cyclo ./user/llcc68_driver-master/src/llcc68_driver_version.d ./user/llcc68_driver-master/src/llcc68_driver_version.o ./user/llcc68_driver-master/src/llcc68_driver_version.su

.PHONY: clean-user-2f-llcc68_driver-2d-master-2f-src

