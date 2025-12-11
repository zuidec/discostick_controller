################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ui/actions.c \
../Core/Src/ui/images.c \
../Core/Src/ui/screens.c \
../Core/Src/ui/styles.c \
../Core/Src/ui/ui.c \
../Core/Src/ui/vars.c 

OBJS += \
./Core/Src/ui/actions.o \
./Core/Src/ui/images.o \
./Core/Src/ui/screens.o \
./Core/Src/ui/styles.o \
./Core/Src/ui/ui.o \
./Core/Src/ui/vars.o 

C_DEPS += \
./Core/Src/ui/actions.d \
./Core/Src/ui/images.d \
./Core/Src/ui/screens.d \
./Core/Src/ui/styles.d \
./Core/Src/ui/ui.d \
./Core/Src/ui/vars.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/ui/%.o Core/Src/ui/%.su Core/Src/ui/%.cyclo: ../Core/Src/ui/%.c Core/Src/ui/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-ui

clean-Core-2f-Src-2f-ui:
	-$(RM) ./Core/Src/ui/actions.cyclo ./Core/Src/ui/actions.d ./Core/Src/ui/actions.o ./Core/Src/ui/actions.su ./Core/Src/ui/images.cyclo ./Core/Src/ui/images.d ./Core/Src/ui/images.o ./Core/Src/ui/images.su ./Core/Src/ui/screens.cyclo ./Core/Src/ui/screens.d ./Core/Src/ui/screens.o ./Core/Src/ui/screens.su ./Core/Src/ui/styles.cyclo ./Core/Src/ui/styles.d ./Core/Src/ui/styles.o ./Core/Src/ui/styles.su ./Core/Src/ui/ui.cyclo ./Core/Src/ui/ui.d ./Core/Src/ui/ui.o ./Core/Src/ui/ui.su ./Core/Src/ui/vars.cyclo ./Core/Src/ui/vars.d ./Core/Src/ui/vars.o ./Core/Src/ui/vars.su

.PHONY: clean-Core-2f-Src-2f-ui

