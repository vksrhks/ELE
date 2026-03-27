################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (12.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/BSP/modbus/functions/mbfunccoils.c \
../Drivers/BSP/modbus/functions/mbfuncdiag.c \
../Drivers/BSP/modbus/functions/mbfuncdisc.c \
../Drivers/BSP/modbus/functions/mbfuncholding.c \
../Drivers/BSP/modbus/functions/mbfuncinput.c \
../Drivers/BSP/modbus/functions/mbfuncother.c \
../Drivers/BSP/modbus/functions/mbutils.c 

OBJS += \
./Drivers/BSP/modbus/functions/mbfunccoils.o \
./Drivers/BSP/modbus/functions/mbfuncdiag.o \
./Drivers/BSP/modbus/functions/mbfuncdisc.o \
./Drivers/BSP/modbus/functions/mbfuncholding.o \
./Drivers/BSP/modbus/functions/mbfuncinput.o \
./Drivers/BSP/modbus/functions/mbfuncother.o \
./Drivers/BSP/modbus/functions/mbutils.o 

C_DEPS += \
./Drivers/BSP/modbus/functions/mbfunccoils.d \
./Drivers/BSP/modbus/functions/mbfuncdiag.d \
./Drivers/BSP/modbus/functions/mbfuncdisc.d \
./Drivers/BSP/modbus/functions/mbfuncholding.d \
./Drivers/BSP/modbus/functions/mbfuncinput.d \
./Drivers/BSP/modbus/functions/mbfuncother.d \
./Drivers/BSP/modbus/functions/mbutils.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/BSP/modbus/functions/%.o Drivers/BSP/modbus/functions/%.su Drivers/BSP/modbus/functions/%.cyclo: ../Drivers/BSP/modbus/functions/%.c Drivers/BSP/modbus/functions/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DUSE_HAL_DRIVER -DSTM32F746xx -D__FPU_PRESENT -DARM_MATH_CM7 -DDEBUG -c -I../Drivers/BSP/modbus/rtu -I../Middlewares/Third_Party/LwIP/src/include/netif/ppp -I../Drivers/BSP/modbus/port -I../Drivers/BSP/STM32746G-Discovery -I../Middlewares/Third_Party/LwIP/src/include/compat/stdc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/BSP/modbus/include -I../Middlewares/Third_Party/LwIP/system/arch -I../Middlewares/Third_Party/LwIP/src/include -I../Middlewares/Third_Party/LwIP/src/include/compat/posix -I../Core/Inc -I../Drivers/BSP/Components -I../Middlewares/Third_Party/LwIP/src/include/lwip -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/arpa -I../Middlewares/Third_Party/LwIP/system -I../Middlewares/Third_Party/LwIP/src/include/lwip/priv -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Middlewares/Third_Party/LwIP/src/include/lwip/prot -I../Middlewares/Third_Party/LwIP/src/include/lwip/apps -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/sys -I../Drivers/CMSIS/DSP/include -I../Drivers/CMSIS/Include -I../Drivers/BSP/modbus/tcp -I../Middlewares/Third_Party/LwIP/src/include/compat/posix/net -I../Middlewares/Third_Party/LwIP/src/include/netif -I../Core/Startup/LWIP/App -I../Core/Startup/LWIP/Target -O0 -ffunction-sections -fdata-sections -Wall -fcommon -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-BSP-2f-modbus-2f-functions

clean-Drivers-2f-BSP-2f-modbus-2f-functions:
	-$(RM) ./Drivers/BSP/modbus/functions/mbfunccoils.cyclo ./Drivers/BSP/modbus/functions/mbfunccoils.d ./Drivers/BSP/modbus/functions/mbfunccoils.o ./Drivers/BSP/modbus/functions/mbfunccoils.su ./Drivers/BSP/modbus/functions/mbfuncdiag.cyclo ./Drivers/BSP/modbus/functions/mbfuncdiag.d ./Drivers/BSP/modbus/functions/mbfuncdiag.o ./Drivers/BSP/modbus/functions/mbfuncdiag.su ./Drivers/BSP/modbus/functions/mbfuncdisc.cyclo ./Drivers/BSP/modbus/functions/mbfuncdisc.d ./Drivers/BSP/modbus/functions/mbfuncdisc.o ./Drivers/BSP/modbus/functions/mbfuncdisc.su ./Drivers/BSP/modbus/functions/mbfuncholding.cyclo ./Drivers/BSP/modbus/functions/mbfuncholding.d ./Drivers/BSP/modbus/functions/mbfuncholding.o ./Drivers/BSP/modbus/functions/mbfuncholding.su ./Drivers/BSP/modbus/functions/mbfuncinput.cyclo ./Drivers/BSP/modbus/functions/mbfuncinput.d ./Drivers/BSP/modbus/functions/mbfuncinput.o ./Drivers/BSP/modbus/functions/mbfuncinput.su ./Drivers/BSP/modbus/functions/mbfuncother.cyclo ./Drivers/BSP/modbus/functions/mbfuncother.d ./Drivers/BSP/modbus/functions/mbfuncother.o ./Drivers/BSP/modbus/functions/mbfuncother.su ./Drivers/BSP/modbus/functions/mbutils.cyclo ./Drivers/BSP/modbus/functions/mbutils.d ./Drivers/BSP/modbus/functions/mbutils.o ./Drivers/BSP/modbus/functions/mbutils.su

.PHONY: clean-Drivers-2f-BSP-2f-modbus-2f-functions

