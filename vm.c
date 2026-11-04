#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef enum {
  R_ACCU, /* Accumulator */
  R_BASE, /* Base */
  R_CNTR, /* Counter */
  R_DATA, /* Data */
  R_SRCE, /* Source */
  R_DEST, /* Destination */
  R_SPTR, /* Stack Pointer */
  R_IPTR, /* Instruction Pointer */
  R_FLGS, /* Flags */
} REGISTERS;

typedef enum {
  OPC_NO_OP, /* No operation */
  OPC_STK_PSH, /* Push value into the stack */
  OPC_STK_POP, /* Pop last value from the top of the stack */
  OPC_STK_PK, /* Peek the stack */
  OPC_ADD_RI, /* Add immediate value to the register value */
  OPC_ADD_RR, /* Add value from one register to value from another register */
  OPC_ADD_RM, /* Add value from register to the value from memory */
  OPC_CMP_RI, /* Compare register value to immediate value */
  OPC_CMP_RR, /* Compare values in to registers */
  OPC_CMP_RM, /* Compare register value and value from memory */
  OPC_JMP_TO, /* Jump to address */
  OPC_JMP_GT, /* Jump if greater than */
  OPC_JMP_LT, /* Jump if lower than */
  OPC_JMP_EQ, /* Jump if equals */
} OPCODE;

typedef struct code {
	OPCODE opcode;
	void* data;
} code_t;

uint32_t registers[10];

typedef struct stack {
	uint32_t data;
} stack_t;

stack_t stack[512];
size_t stack_size = sizeof(stack) / sizeof(stack[0]);

void stack_push(stack_t stack[], size_t stack_length, uint32_t data) {
	uint32_t stack_pointer = registers[R_SPTR];

	if(stack_pointer < stack_length-2 && stack_pointer > -1) {
		stack[++stack_pointer].data = data;
	}

	registers[R_IPTR]++;
} 

void stack_pop(stack_t stack[], size_t stack_length) {
	uint32_t stack_pointer = registers[R_SPTR];

	if(stack_pointer < stack_length-2 && stack_pointer > -1) {
		registers[R_ACCU] = stack[stack_pointer].data;
		memset(&stack[stack_pointer], 0, sizeof(stack_t));
	}

	registers[R_IPTR]++;
}

void decode_execute(code_t loc) {
	switch(loc.opcode) {
		case OPC_NO_OP:
			puts("NOP");
			// ip++
			break;
		case OPC_STK_PSH:
			if(loc.data) {
				uint32_t value = *(uint32_t*) loc.data;
				stack_push(stack, stack_size, value);
				puts("PUSH");
			}
			else {
				puts("Zesranie");
			}
			
		default:
			break;
	}
}

int main(int argc, char** argv) {
	code_t programme[] = {
		{ OPC_NO_OP, NULL },
		{ OPC_NO_OP, NULL },
		{ OPC_STK_PSH, (void*) 10 },
	};

	size_t programme_length = sizeof(programme) / sizeof(programme[0]);

	for(int i = 0; i < programme_length; i++) {
		decode_execute(programme[i]);
	}


	
  return 0;
}

