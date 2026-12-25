################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../User/Bsp/sw/bsp_sw.c 

OBJS += \
./User/Bsp/sw/bsp_sw.o 

C_DEPS += \
./User/Bsp/sw/bsp_sw.d 


# Each subdirectory must supply rules for building sources it contributes
User/Bsp/sw/%.o User/Bsp/sw/%.su User/Bsp/sw/%.cyclo: ../User/Bsp/sw/%.c User/Bsp/sw/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I../User/App -I../User/App/demo -I../User/App/it -I../User/App/main -I../User/App/protocol -I../User/Bsp -I../User/Bsp/beep -I../User/Bsp/debug -I../User/Bsp/delay -I../User/Bsp/dma -I../User/Bsp/led -I../User/Bsp/light_sensor -I../User/Bsp/lora -I../User/Bsp/lora/driver -I../User/Bsp/sw -I../User/Common -I../User/Common/log -I../User/Components -I../User/Components/dht22 -I../User/Components/jw01_co2 -I../User/Components/oled -I../User/Components/oled/font -I../User/Components/oled/font/size8 -I../User/Components/oled/font/size12 -I../User/Components/oled/font/size16 -I../User/Components/oled/font/size24 -I../User/Components/oled/font/size32 -I../User/Components/oled/font/size40 -I../User/Components/oled/font/size48 -I../User/Components/oled/font/size64 -I../User/Components/oled/image -I../User/Components/soil -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -finput-charset=GBK -fexec-charset=GBK -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-User-2f-Bsp-2f-sw

clean-User-2f-Bsp-2f-sw:
	-$(RM) ./User/Bsp/sw/bsp_sw.cyclo ./User/Bsp/sw/bsp_sw.d ./User/Bsp/sw/bsp_sw.o ./User/Bsp/sw/bsp_sw.su

.PHONY: clean-User-2f-Bsp-2f-sw

