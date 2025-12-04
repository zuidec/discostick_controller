################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.c \
../Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.c \
../Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.c 

OBJS += \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.o \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.o \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.o 

C_DEPS += \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.d \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.d \
./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/src/draw/dma2d/%.o Drivers/lvgl/src/draw/dma2d/%.su Drivers/lvgl/src/draw/dma2d/%.cyclo: ../Drivers/lvgl/src/draw/dma2d/%.c Drivers/lvgl/src/draw/dma2d/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-dma2d

clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-dma2d:
	-$(RM) ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.cyclo ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.d ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.o ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d.su ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.cyclo ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.d ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.o ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_fill.su ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.cyclo ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.d ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.o ./Drivers/lvgl/src/draw/dma2d/lv_draw_dma2d_img.su

.PHONY: clean-Drivers-2f-lvgl-2f-src-2f-draw-2f-dma2d

