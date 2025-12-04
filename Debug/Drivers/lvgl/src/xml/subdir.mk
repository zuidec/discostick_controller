################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/lvgl/src/xml/lv_xml.c \
../Drivers/lvgl/src/xml/lv_xml_base_types.c \
../Drivers/lvgl/src/xml/lv_xml_component.c \
../Drivers/lvgl/src/xml/lv_xml_load.c \
../Drivers/lvgl/src/xml/lv_xml_parser.c \
../Drivers/lvgl/src/xml/lv_xml_style.c \
../Drivers/lvgl/src/xml/lv_xml_test.c \
../Drivers/lvgl/src/xml/lv_xml_translation.c \
../Drivers/lvgl/src/xml/lv_xml_update.c \
../Drivers/lvgl/src/xml/lv_xml_utils.c \
../Drivers/lvgl/src/xml/lv_xml_widget.c 

OBJS += \
./Drivers/lvgl/src/xml/lv_xml.o \
./Drivers/lvgl/src/xml/lv_xml_base_types.o \
./Drivers/lvgl/src/xml/lv_xml_component.o \
./Drivers/lvgl/src/xml/lv_xml_load.o \
./Drivers/lvgl/src/xml/lv_xml_parser.o \
./Drivers/lvgl/src/xml/lv_xml_style.o \
./Drivers/lvgl/src/xml/lv_xml_test.o \
./Drivers/lvgl/src/xml/lv_xml_translation.o \
./Drivers/lvgl/src/xml/lv_xml_update.o \
./Drivers/lvgl/src/xml/lv_xml_utils.o \
./Drivers/lvgl/src/xml/lv_xml_widget.o 

C_DEPS += \
./Drivers/lvgl/src/xml/lv_xml.d \
./Drivers/lvgl/src/xml/lv_xml_base_types.d \
./Drivers/lvgl/src/xml/lv_xml_component.d \
./Drivers/lvgl/src/xml/lv_xml_load.d \
./Drivers/lvgl/src/xml/lv_xml_parser.d \
./Drivers/lvgl/src/xml/lv_xml_style.d \
./Drivers/lvgl/src/xml/lv_xml_test.d \
./Drivers/lvgl/src/xml/lv_xml_translation.d \
./Drivers/lvgl/src/xml/lv_xml_update.d \
./Drivers/lvgl/src/xml/lv_xml_utils.d \
./Drivers/lvgl/src/xml/lv_xml_widget.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/lvgl/src/xml/%.o Drivers/lvgl/src/xml/%.su Drivers/lvgl/src/xml/%.cyclo: ../Drivers/lvgl/src/xml/%.c Drivers/lvgl/src/xml/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx -c -I../Core/Inc -I/home/zuidec/programming/stmcube/discostick_controller/Drivers -I../USB_DEVICE/App -I../USB_DEVICE/Target -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/lvgl" -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Device/ST/STM32H7xx/Include -I/home/zuidec/STM32Cube/Repository/STM32Cube_FW_H7_V1.12.1/Drivers/CMSIS/Include -I../Drivers/STM32H7xx_HAL_Driver/Inc -I../Drivers/STM32H7xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -I../Drivers/CMSIS/Device/ST/STM32H7xx/Include -I../Drivers/CMSIS/Include -I"/home/zuidec/programming/stmcube/discostick_controller/Drivers/ft6336u" -I"/home/zuidec/programming/stmcube/discostick_controller/Core/Src/ui" -O2 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-lvgl-2f-src-2f-xml

clean-Drivers-2f-lvgl-2f-src-2f-xml:
	-$(RM) ./Drivers/lvgl/src/xml/lv_xml.cyclo ./Drivers/lvgl/src/xml/lv_xml.d ./Drivers/lvgl/src/xml/lv_xml.o ./Drivers/lvgl/src/xml/lv_xml.su ./Drivers/lvgl/src/xml/lv_xml_base_types.cyclo ./Drivers/lvgl/src/xml/lv_xml_base_types.d ./Drivers/lvgl/src/xml/lv_xml_base_types.o ./Drivers/lvgl/src/xml/lv_xml_base_types.su ./Drivers/lvgl/src/xml/lv_xml_component.cyclo ./Drivers/lvgl/src/xml/lv_xml_component.d ./Drivers/lvgl/src/xml/lv_xml_component.o ./Drivers/lvgl/src/xml/lv_xml_component.su ./Drivers/lvgl/src/xml/lv_xml_load.cyclo ./Drivers/lvgl/src/xml/lv_xml_load.d ./Drivers/lvgl/src/xml/lv_xml_load.o ./Drivers/lvgl/src/xml/lv_xml_load.su ./Drivers/lvgl/src/xml/lv_xml_parser.cyclo ./Drivers/lvgl/src/xml/lv_xml_parser.d ./Drivers/lvgl/src/xml/lv_xml_parser.o ./Drivers/lvgl/src/xml/lv_xml_parser.su ./Drivers/lvgl/src/xml/lv_xml_style.cyclo ./Drivers/lvgl/src/xml/lv_xml_style.d ./Drivers/lvgl/src/xml/lv_xml_style.o ./Drivers/lvgl/src/xml/lv_xml_style.su ./Drivers/lvgl/src/xml/lv_xml_test.cyclo ./Drivers/lvgl/src/xml/lv_xml_test.d ./Drivers/lvgl/src/xml/lv_xml_test.o ./Drivers/lvgl/src/xml/lv_xml_test.su ./Drivers/lvgl/src/xml/lv_xml_translation.cyclo ./Drivers/lvgl/src/xml/lv_xml_translation.d ./Drivers/lvgl/src/xml/lv_xml_translation.o ./Drivers/lvgl/src/xml/lv_xml_translation.su ./Drivers/lvgl/src/xml/lv_xml_update.cyclo ./Drivers/lvgl/src/xml/lv_xml_update.d ./Drivers/lvgl/src/xml/lv_xml_update.o ./Drivers/lvgl/src/xml/lv_xml_update.su ./Drivers/lvgl/src/xml/lv_xml_utils.cyclo ./Drivers/lvgl/src/xml/lv_xml_utils.d ./Drivers/lvgl/src/xml/lv_xml_utils.o ./Drivers/lvgl/src/xml/lv_xml_utils.su ./Drivers/lvgl/src/xml/lv_xml_widget.cyclo ./Drivers/lvgl/src/xml/lv_xml_widget.d ./Drivers/lvgl/src/xml/lv_xml_widget.o ./Drivers/lvgl/src/xml/lv_xml_widget.su

.PHONY: clean-Drivers-2f-lvgl-2f-src-2f-xml

