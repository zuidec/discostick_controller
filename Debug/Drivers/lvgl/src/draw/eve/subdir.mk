################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/src/draw/eve/lv_draw_eve.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_image.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_line.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.c \
../Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.c \
../Drivers/lvgl/src/draw/eve/lv_eve.c 

OBJS += \
./Drivers/lvgl/src/draw/eve/lv_draw_eve.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.o \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.o \
./Drivers/lvgl/src/draw/eve/lv_eve.o 

C_DEPS += \
./Drivers/lvgl/src/draw/eve/lv_draw_eve.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.d \
./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.d \
./Drivers/lvgl/src/draw/eve/lv_eve.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/src/draw/eve/%.o Drivers/lvgl/src/draw/eve/%.su Drivers/lvgl/src/draw/eve/%.cyclo: ../Drivers/lvgl/src/draw/eve/%.c Drivers/lvgl/src/draw/eve/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-eve

clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-eve:
	-$(RM) ./Drivers/lvgl/src/draw/eve/lv_draw_eve.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_arc.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_fill.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_image.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_letter.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_line.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_ram_g.su ./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.cyclo ./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.d ./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.o ./Drivers/lvgl/src/draw/eve/lv_draw_eve_triangle.su ./Drivers/lvgl/src/draw/eve/lv_eve.cyclo ./Drivers/lvgl/src/draw/eve/lv_eve.d ./Drivers/lvgl/src/draw/eve/lv_eve.o ./Drivers/lvgl/src/draw/eve/lv_eve.su

.PHONY: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-eve

