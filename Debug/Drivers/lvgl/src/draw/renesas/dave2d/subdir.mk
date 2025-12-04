################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.c \
../Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.c 

OBJS += \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.o \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.o 

C_DEPS += \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.d \
./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/src/draw/renesas/dave2d/%.o Drivers/lvgl/src/draw/renesas/dave2d/%.su Drivers/lvgl/src/draw/renesas/dave2d/%.cyclo: ../Drivers/lvgl/src/draw/renesas/dave2d/%.c Drivers/lvgl/src/draw/renesas/dave2d/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-renesas-2f-dave2d

clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-renesas-2f-dave2d:
	-$(RM) ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_arc.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_border.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_fill.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_image.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_label.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_line.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_mask_rectangle.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_triangle.su ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.cyclo ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.d ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.o ./Drivers/lvgl/src/draw/renesas/dave2d/lv_draw_dave2d_utils.su

.PHONY: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-renesas-2f-dave2d

