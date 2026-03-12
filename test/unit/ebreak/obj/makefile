################################################################################
# MRS Version: 1.9.1
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Startup/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
image.bin \

SECONDARY_LIST += \
image.lst \

SECONDARY_SIZE += \
image.siz \


# All Target
all: image.elf secondary-outputs

# Tool invocations
image.elf: $(OBJS) $(USER_OBJS)
	@	@	riscv-none-embed-gcc -march=rv32ima -mabi=ilp32 -msmall-data-limit=8 -msave-restore -O0 -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -T "D:\riscv-sim\test\unit\ebreak\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -Wl,-Map,"image.map" --specs=nano.specs --specs=nosys.specs -o "image.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@	@
image.bin: image.elf
	@	riscv-none-embed-objcopy -O binary "image.elf"  "image.bin"
	@	@
image.lst: image.elf
	@	riscv-none-embed-objdump --all-headers --demangle --disassemble "image.elf" > "image.lst"
	@	@
image.siz: image.elf
	@	riscv-none-embed-size --format=berkeley "image.elf"
	@	@
# Other Targets
clean:
	-$(RM) $(ASM_UPPER_DEPS)$(OBJS)$(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_DEPS)$(S_UPPER_DEPS)$(C_DEPS) image.elf
	-@
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
