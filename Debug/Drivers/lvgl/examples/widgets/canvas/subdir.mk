################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.c \
../Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.c 

OBJS += \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.o \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.o 

C_DEPS += \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.d \
./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/examples/widgets/canvas/%.o Drivers/lvgl/examples/widgets/canvas/%.su Drivers/lvgl/examples/widgets/canvas/%.cyclo: ../Drivers/lvgl/examples/widgets/canvas/%.c Drivers/lvgl/examples/widgets/canvas/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-examples-2f-widgets-2f-canvas

clean-Drivers-2f-lvgl-2f-examples-2f-widgets-2f-canvas:
	-$(RM) ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_1.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_10.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_11.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_12.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_2.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_3.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_4.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_5.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_6.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_7.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_8.su ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.cyclo ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.d ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.o ./Drivers/lvgl/examples/widgets/canvas/lv_example_canvas_9.su

.PHONY: clean-Drivers-2f-lvgl-2f-examples-2f-widgets-2f-canvas

