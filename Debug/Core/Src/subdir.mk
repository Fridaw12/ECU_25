################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/adc_reading.c \
../Core/Src/can_custom.c \
../Core/Src/main.c \
../Core/Src/pin_mode_activation.c \
../Core/Src/plausibility_checks.c \
../Core/Src/reveal.c \
../Core/Src/sensor_calibration.c \
../Core/Src/sensor_input_calulations.c \
../Core/Src/stm32f7xx_hal_msp.c \
../Core/Src/stm32f7xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32f7xx.c \
../Core/Src/vehicle_data.c 

OBJS += \
./Core/Src/adc_reading.o \
./Core/Src/can_custom.o \
./Core/Src/main.o \
./Core/Src/pin_mode_activation.o \
./Core/Src/plausibility_checks.o \
./Core/Src/reveal.o \
./Core/Src/sensor_calibration.o \
./Core/Src/sensor_input_calulations.o \
./Core/Src/stm32f7xx_hal_msp.o \
./Core/Src/stm32f7xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32f7xx.o \
./Core/Src/vehicle_data.o 

C_DEPS += \
./Core/Src/adc_reading.d \
./Core/Src/can_custom.d \
./Core/Src/main.d \
./Core/Src/pin_mode_activation.d \
./Core/Src/plausibility_checks.d \
./Core/Src/reveal.d \
./Core/Src/sensor_calibration.d \
./Core/Src/sensor_input_calulations.d \
./Core/Src/stm32f7xx_hal_msp.d \
./Core/Src/stm32f7xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32f7xx.d \
./Core/Src/vehicle_data.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F722xx -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/adc_reading.cyclo ./Core/Src/adc_reading.d ./Core/Src/adc_reading.o ./Core/Src/adc_reading.su ./Core/Src/can_custom.cyclo ./Core/Src/can_custom.d ./Core/Src/can_custom.o ./Core/Src/can_custom.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/pin_mode_activation.cyclo ./Core/Src/pin_mode_activation.d ./Core/Src/pin_mode_activation.o ./Core/Src/pin_mode_activation.su ./Core/Src/plausibility_checks.cyclo ./Core/Src/plausibility_checks.d ./Core/Src/plausibility_checks.o ./Core/Src/plausibility_checks.su ./Core/Src/reveal.cyclo ./Core/Src/reveal.d ./Core/Src/reveal.o ./Core/Src/reveal.su ./Core/Src/sensor_calibration.cyclo ./Core/Src/sensor_calibration.d ./Core/Src/sensor_calibration.o ./Core/Src/sensor_calibration.su ./Core/Src/sensor_input_calulations.cyclo ./Core/Src/sensor_input_calulations.d ./Core/Src/sensor_input_calulations.o ./Core/Src/sensor_input_calulations.su ./Core/Src/stm32f7xx_hal_msp.cyclo ./Core/Src/stm32f7xx_hal_msp.d ./Core/Src/stm32f7xx_hal_msp.o ./Core/Src/stm32f7xx_hal_msp.su ./Core/Src/stm32f7xx_it.cyclo ./Core/Src/stm32f7xx_it.d ./Core/Src/stm32f7xx_it.o ./Core/Src/stm32f7xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32f7xx.cyclo ./Core/Src/system_stm32f7xx.d ./Core/Src/system_stm32f7xx.o ./Core/Src/system_stm32f7xx.su ./Core/Src/vehicle_data.cyclo ./Core/Src/vehicle_data.d ./Core/Src/vehicle_data.o ./Core/Src/vehicle_data.su

.PHONY: clean-Core-2f-Src

