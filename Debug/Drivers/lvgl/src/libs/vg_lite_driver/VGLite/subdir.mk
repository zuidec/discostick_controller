################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.c \
../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.c \
../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.c \
../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.c \
../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.c 

OBJS += \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.o \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.o \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.o \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.o \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.o 

C_DEPS += \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.d \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.d \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.d \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.d \
./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/src/libs/vg_lite_driver/VGLite/%.o Drivers/lvgl/src/libs/vg_lite_driver/VGLite/%.su Drivers/lvgl/src/libs/vg_lite_driver/VGLite/%.cyclo: ../Drivers/lvgl/src/libs/vg_lite_driver/VGLite/%.c Drivers/lvgl/src/libs/vg_lite_driver/VGLite/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-src-2f-libs-2f-vg_lite_driver-2f-VGLite

clean-Drivers-2f-lvgl-2f-src-2f-libs-2f-vg_lite_driver-2f-VGLite:
	-$(RM) ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.cyclo ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.d ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.o ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite.su ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.cyclo ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.d ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.o ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_image.su ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.cyclo ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.d ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.o ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_matrix.su ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.cyclo ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.d ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.o ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_path.su ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.cyclo ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.d ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.o ./Drivers/lvgl/src/libs/vg_lite_driver/VGLite/vg_lite_stroke.su

.PHONY: clean-Drivers-2f-lvgl-2f-src-2f-libs-2f-vg_lite_driver-2f-VGLite

