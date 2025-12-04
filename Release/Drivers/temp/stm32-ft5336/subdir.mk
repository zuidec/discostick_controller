################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/temp/stm32-ft5336/ft5336.c \
../Drivers/temp/stm32-ft5336/ft5336_reg.c 

OBJS += \
./Drivers/temp/stm32-ft5336/ft5336.o \
./Drivers/temp/stm32-ft5336/ft5336_reg.o 

C_DEPS += \
./Drivers/temp/stm32-ft5336/ft5336.d \
./Drivers/temp/stm32-ft5336/ft5336_reg.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/temp/stm32-ft5336/%.o Drivers/temp/stm32-ft5336/%.su Drivers/temp/stm32-ft5336/%.cyclo: ../Drivers/temp/stm32-ft5336/%.c Drivers/temp/stm32-ft5336/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers" -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -O3 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-temp-2f-stm32-2d-ft5336

clean-Drivers-2f-temp-2f-stm32-2d-ft5336:
	-$(RM) ./Drivers/temp/stm32-ft5336/ft5336.cyclo ./Drivers/temp/stm32-ft5336/ft5336.d ./Drivers/temp/stm32-ft5336/ft5336.o ./Drivers/temp/stm32-ft5336/ft5336.su ./Drivers/temp/stm32-ft5336/ft5336_reg.cyclo ./Drivers/temp/stm32-ft5336/ft5336_reg.d ./Drivers/temp/stm32-ft5336/ft5336_reg.o ./Drivers/temp/stm32-ft5336/ft5336_reg.su

.PHONY: clean-Drivers-2f-temp-2f-stm32-2d-ft5336

