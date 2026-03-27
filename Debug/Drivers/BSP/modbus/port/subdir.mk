################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP/modbus/port/portevent.c \
../Drivers/BSP/modbus/port/portother.c \
../Drivers/BSP/modbus/port/portserial.c \
../Drivers/BSP/modbus/port/porttcp.c \
../Drivers/BSP/modbus/port/porttimer.c 

OBJS += \
./Drivers/BSP/modbus/port/portevent.o \
./Drivers/BSP/modbus/port/portother.o \
./Drivers/BSP/modbus/port/portserial.o \
./Drivers/BSP/modbus/port/porttcp.o \
./Drivers/BSP/modbus/port/porttimer.o 

C_DEPS += \
./Drivers/BSP/modbus/port/portevent.d \
./Drivers/BSP/modbus/port/portother.d \
./Drivers/BSP/modbus/port/portserial.d \
./Drivers/BSP/modbus/port/porttcp.d \
./Drivers/BSP/modbus/port/porttimer.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/modbus/port/%.o Drivers/BSP/modbus/port/%.su Drivers/BSP/modbus/port/%.cyclo: ../Drivers/BSP/modbus/port/%.c Drivers/BSP/modbus/port/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DUSE_HAL_DRIVER -DSTM32F746xx -D__FPU_PRESENT -DARM_MATH_CM7 -DDEBUG -c -I../Drivers/BSP/modbus/rtu -I../Middlewares/Third_Party/LwIP/src/include/netif/ppp -I../Drivers/BSP/modbus/port -I../Drivers/BSP/STM32746G-Discovery -I../Middlewares/Third_Party/LwIP/src/include/compat/stdc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/BSP/modbus/include -I../Middlewares/Third_Party/LwIP/system/arch -I../Middlewares/Third_Party/LwIP/src/include -I../Middlewares/Third_Party/LwIP/src/include/compat/posix -I../Core/Inc -I../Drivers/BSP/Components -I../Middlewares/Third_Party/LwIP/src/include/lwip -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa -I../Middlewares/Third_Party/LwIP/system -I../Middlewares/Third_Party/LwIP/src/include/lwip/priv -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Middlewares/Third_Party/LwIP/src/include/lwip/prot -I../Middlewares/Third_Party/LwIP/src/include/lwip/apps -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/sys -I../Drivers/CMSIS/DSP/include -I../Drivers/CMSIS/Include -I../Drivers/BSP/modbus/tcp -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/net -I../Middlewares/Third_Party/LwIP/src/include/netif -I../Core/Startup/LWIP/App -I../Core/Startup/LWIP/Target -O0 -ffunction-sections -fdata-sections -Wall -fcommon -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-modbus-2f-port

clean-Drivers-2f-BSP-2f-modbus-2f-port:
	-$(RM) ./Drivers/BSP/modbus/port/portevent.cyclo ./Drivers/BSP/modbus/port/portevent.d ./Drivers/BSP/modbus/port/portevent.o ./Drivers/BSP/modbus/port/portevent.su ./Drivers/BSP/modbus/port/portother.cyclo ./Drivers/BSP/modbus/port/portother.d ./Drivers/BSP/modbus/port/portother.o ./Drivers/BSP/modbus/port/portother.su ./Drivers/BSP/modbus/port/portserial.cyclo ./Drivers/BSP/modbus/port/portserial.d ./Drivers/BSP/modbus/port/portserial.o ./Drivers/BSP/modbus/port/portserial.su ./Drivers/BSP/modbus/port/porttcp.cyclo ./Drivers/BSP/modbus/port/porttcp.d ./Drivers/BSP/modbus/port/porttcp.o ./Drivers/BSP/modbus/port/porttcp.su ./Drivers/BSP/modbus/port/porttimer.cyclo ./Drivers/BSP/modbus/port/porttimer.d ./Drivers/BSP/modbus/port/porttimer.o ./Drivers/BSP/modbus/port/porttimer.su

.PHONY: clean-Drivers-2f-BSP-2f-modbus-2f-port

