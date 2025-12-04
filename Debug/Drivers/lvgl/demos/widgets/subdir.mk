################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/demos/widgets/lv_demo_widgets.c \
../Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.c \
../Drivers/lvgl/demos/widgets/lv_demo_widgets_components.c \
../Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.c \
../Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.c 

OBJS += \
./Drivers/lvgl/demos/widgets/lv_demo_widgets.o \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.o \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.o \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.o \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.o 

C_DEPS += \
./Drivers/lvgl/demos/widgets/lv_demo_widgets.d \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.d \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.d \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.d \
./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/demos/widgets/%.o Drivers/lvgl/demos/widgets/%.su Drivers/lvgl/demos/widgets/%.cyclo: ../Drivers/lvgl/demos/widgets/%.c Drivers/lvgl/demos/widgets/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-demos-2f-widgets

clean-Drivers-2f-lvgl-2f-demos-2f-widgets:
	-$(RM) ./Drivers/lvgl/demos/widgets/lv_demo_widgets.cyclo ./Drivers/lvgl/demos/widgets/lv_demo_widgets.d ./Drivers/lvgl/demos/widgets/lv_demo_widgets.o ./Drivers/lvgl/demos/widgets/lv_demo_widgets.su ./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.cyclo ./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.d ./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.o ./Drivers/lvgl/demos/widgets/lv_demo_widgets_analytics.su ./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.cyclo ./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.d ./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.o ./Drivers/lvgl/demos/widgets/lv_demo_widgets_components.su ./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.cyclo ./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.d ./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.o ./Drivers/lvgl/demos/widgets/lv_demo_widgets_profile.su ./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.cyclo ./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.d ./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.o ./Drivers/lvgl/demos/widgets/lv_demo_widgets_shop.su

.PHONY: clean-Drivers-2f-lvgl-2f-demos-2f-widgets

