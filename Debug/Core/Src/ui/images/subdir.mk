################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/ui/images/ui_image_gear_32x32_icon.c \
../Core/Src/ui/images/ui_image_icon_backarrow.c \
../Core/Src/ui/images/ui_image_icon_gear.c 

OBJS += \
./Core/Src/ui/images/ui_image_gear_32x32_icon.o \
./Core/Src/ui/images/ui_image_icon_backarrow.o \
./Core/Src/ui/images/ui_image_icon_gear.o 

C_DEPS += \
./Core/Src/ui/images/ui_image_gear_32x32_icon.d \
./Core/Src/ui/images/ui_image_icon_backarrow.d \
./Core/Src/ui/images/ui_image_icon_gear.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/ui/images/%.o Core/Src/ui/images/%.su Core/Src/ui/images/%.cyclo: ../Core/Src/ui/images/%.c Core/Src/ui/images/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-ui-2f-images

clean-Core-2f-Src-2f-ui-2f-images:
	-$(RM) ./Core/Src/ui/images/ui_image_gear_32x32_icon.cyclo ./Core/Src/ui/images/ui_image_gear_32x32_icon.d ./Core/Src/ui/images/ui_image_gear_32x32_icon.o ./Core/Src/ui/images/ui_image_gear_32x32_icon.su ./Core/Src/ui/images/ui_image_icon_backarrow.cyclo ./Core/Src/ui/images/ui_image_icon_backarrow.d ./Core/Src/ui/images/ui_image_icon_backarrow.o ./Core/Src/ui/images/ui_image_icon_backarrow.su ./Core/Src/ui/images/ui_image_icon_gear.cyclo ./Core/Src/ui/images/ui_image_icon_gear.d ./Core/Src/ui/images/ui_image_icon_gear.o ./Core/Src/ui/images/ui_image_icon_gear.su

.PHONY: clean-Core-2f-Src-2f-ui-2f-images

