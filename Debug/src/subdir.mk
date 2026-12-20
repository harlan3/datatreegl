################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/layout.cpp \
../src/main.cpp \
../src/mindmap.cpp \
../src/renderer.cpp \
../src/tinyxml2.cpp 

CPP_DEPS += \
./src/layout.d \
./src/main.d \
./src/mindmap.d \
./src/renderer.d \
./src/tinyxml2.d 

OBJS += \
./src/layout.o \
./src/main.o \
./src/mindmap.o \
./src/renderer.o \
./src/tinyxml2.o 


# Each subdirectory must supply rules for building sources it contributes
src/%.o: ../src/%.cpp src/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -I"/home/harlan/eclipse-cpp-workspace/datatreegl/include" -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src

clean-src:
	-$(RM) ./src/layout.d ./src/layout.o ./src/main.d ./src/main.o ./src/mindmap.d ./src/mindmap.o ./src/renderer.d ./src/renderer.o ./src/tinyxml2.d ./src/tinyxml2.o

.PHONY: clean-src

