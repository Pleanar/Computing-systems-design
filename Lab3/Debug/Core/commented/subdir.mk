################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (10.3-2021.10)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/commented/button_driver.c 

OBJS += \
./Core/commented/button_driver.o 

C_DEPS += \
./Core/commented/button_driver.d 


# Each subdirectory must supply rules for building sources it contributes
Core/commented/%.o Core/commented/%.su: ../Core/commented/%.c Core/commented/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F427xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-commented

clean-Core-2f-commented:
	-$(RM) ./Core/commented/button_driver.d ./Core/commented/button_driver.o ./Core/commented/button_driver.su

.PHONY: clean-Core-2f-commented

