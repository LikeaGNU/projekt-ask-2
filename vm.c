#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "vm.h"

/*
static stack_t stack[STACK_SIZE];
static mem_t memory[MEMORY_SIZE];
static reg_t registers[REG_NUM];
*/

stack_t stack[STACK_SIZE];
mem_t memory[MEMORY_SIZE];
reg_t registers[REG_NUM];

int main(int argc, char** argv) {
	for(int i = 0; i < REG_NUM; i++) {
		registers[i] = EMPTY_VALUE;
	}

	for(int i = 0; i < STACK_SIZE; i++) {
		stack[i] = EMPTY_VALUE;
	}

	for(int i = 0; i < MEMORY_SIZE; i++) {
		memory[i] = EMPTY_VALUE;
	}


	#if defined(__has_include) && __has_include("asm.h")
		#warning "[+] Znaleziono zewnętrzny plik z kodem maszyny."
		#include "asm.h"
	#else
		#warning "[!] Nie znaleziono pliku z kodem maszyny."
		#ifndef __ASM__
		#define __ASM__

		code_t code[] = {
			{ OPC_CALL, { OPC_MODE_I, .opcode_args.i={ .imm=START_ADDR } } },
			{ OPC_MOV, { OPC_MODE_R2R, .opcode_args.r2r={ .reg_src=R_STAK, .reg_dst=R_BASE } } },
			{ OPC_PUSH, { OPC_MODE_I2R, .opcode_args.i2r={ .imm_val=1, .reg_dst=R_STAK } } },
			{ OPC_PUSH, { OPC_MODE_I2R, .opcode_args.i2r={ .imm_val=2, .reg_dst=R_STAK } } },
			{ OPC_PUSH, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_BASE } } },
		};

		#endif
	#endif
		
	while(registers[R_INST] <= ARRLEN(code)) {
		print_vm_info(ARRLEN(code));
		decode_opcode(code[registers[R_INST]]);
		getchar();
	} 

	print_vm_info(ARRLEN(code));

  return 0;
}

void print_stack() {
	for(int i = 0; i < 10; i++) {
		if(i == 0)
			printf("%s", "stack: [ ");
		if(stack[i] == EMPTY_VALUE)
			printf("%s ", "E");
		else
			printf("%d ", stack[i]);

	}
	printf("%s\n", "]");
}

void print_memory() {
	int i;

	for(i = 0; i < MEMORY_SIZE-1 && i < PRINT_LIMIT; i++) {
		if(memory[i] != EMPTY_VALUE) {
			printf("| %4d | ", i+1);
		}
		else {
			puts("");
			break;
		}
	}	

	for(i = 0; i < MEMORY_SIZE-1 && i < PRINT_LIMIT; i++) {
		if(memory[i] != EMPTY_VALUE) {
			printf("| %4d | ", memory[i]);
		}
		else {
			puts("");
			break;
		}
	}	
}

void print_vm_info(size_t code_len) {
	puts("");
	puts("[>] VM state");
	printf("- LOC: %#x\n", code_len); 
	puts("[+] Registers:");

	printf("- Base pointer: %#x\n", registers[R_BASE]);
	printf("- Stack pointer: %#x\n", registers[R_STAK]);
	print_stack();

	printf("- Instruction pointer: %#x\n", registers[R_INST]);
	printf("- Accumulator: %#x\n", registers[R_ACCU]);
	
}

void decode_opcode(code_t loc) {
	registers[R_INST]++;

	opcode_info_t opcode_info = loc.opcode_info;

	if(registers[R_INST] == EMPTY_VALUE) {
		puts("KONIEC PROGRAMU");
		exit(0);
	}

	switch(loc.opcode) {
		case OPC_NOP:
			nop(opcode_info);
			break;
		case OPC_PUSH:
			push(opcode_info);
			break;
		case OPC_POP:
			pop(opcode_info);
			break;
		case OPC_MOV:
			mov(opcode_info);
			break;
		case OPC_ADD:
			add(opcode_info);
			break;
		case OPC_SUB:
			sub(opcode_info);
			break;
		case OPC_CALL:
			call(opcode_info);
			break;
		case OPC_JMP:
			jmp(opcode_info);
			break;
		case OPC_PRT_OUT:
			break;
		case OPC_RET:
			ret(opcode_info);
			break;	
		default:
			abort();
			break;
	}
}

void push(opcode_info_t opcode_info) {
	REGISTER reg;
	ADDR_MODE addr_mode;
	addr_offset_t oft;
	uint32_t imm;
	uint32_t mem;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			push_r(reg, addr_mode, oft);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;
			addr_mode = opcode_info.opcode_args.i.addr_mode;
			oft = opcode_info.opcode_args.i.oft;
			push_i(imm, addr_mode, oft);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			addr_mode = opcode_info.opcode_args.m.addr_mode;
			oft = opcode_info.opcode_args.m.oft;
			push_m(mem, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void add(opcode_info_t opcode_info) {
	REGISTER reg_src;
	REGISTER reg_dst;
	uint32_t imm_val;
	uint32_t mem_src;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			add_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_I2R:
			imm_val = opcode_info.opcode_args.i2r.imm_val;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			add_ir(imm_val, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			addr_mode = opcode_info.opcode_args.m2r.addr_mode;
			add_mr(mem_src, reg_dst, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void sub(opcode_info_t opcode_info) {
	REGISTER reg_src;
	REGISTER reg_dst;
	uint32_t imm_val;
	uint32_t mem_src;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			sub_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_I2R:
			imm_val = opcode_info.opcode_args.i2r.imm_val;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			sub_ir(imm_val, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			addr_mode = opcode_info.opcode_args.m2r.addr_mode;
			sub_mr(mem_src, reg_dst, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void mov(opcode_info_t opcode_info) {
	REGISTER reg_src;
	REGISTER reg_dst;
	uint32_t imm_val;
	uint32_t mem_src;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			mov_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_I2R:
			imm_val = opcode_info.opcode_args.i2r.imm_val;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			mov_ir(imm_val, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			addr_mode = opcode_info.opcode_args.m2r.addr_mode;
			mov_mr(mem_src, reg_dst, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void push_i(uint32_t imm, ADDR_MODE addr_mode, addr_offset_t oft) {
	if(!stack_full()) {	
		// stack[registers[R_STAK]++] = imm;
		stack[++registers[R_STAK]] = imm;
	}
}

void push_m(uint32_t mem_addr, ADDR_MODE addr_mode, addr_offset_t oft) {
	if(mem_addr >= 0 && mem_addr < MEMORY_SIZE) {
		if(!stack_full()) {	
			stack[++registers[R_STAK]] = memory[mem_addr];
		}
	}	
}

void push_r(REGISTER reg, ADDR_MODE addr_mode, addr_offset_t oft) {
	if(reg != R_STAK) {
		//stack[++registers[R_STAK]] = registers[reg];
		stack[++registers[R_STAK]] = registers[reg];
	}
}

void pop_m(uint32_t mem_addr, ADDR_MODE addr_mode, addr_offset_t oft) {
	if(mem_addr >= 0 && mem_addr < MEMORY_SIZE) {
		if(!memory_full() && !stack_empty()) {	
			// stack[registers[R_STAK]--] = memory[mem_addr];
			stack[registers[R_STAK]] = memory[mem_addr];
			stack[registers[R_STAK]] = EMPTY_VALUE;
			registers[R_STAK]--;
		}
	}	
}

void pop_r(REGISTER reg, ADDR_MODE addr_mode, addr_offset_t oft) {
	if(reg != R_STAK && !stack_empty()) {
		registers[reg] = stack[registers[R_STAK]];
		stack[registers[R_STAK]] = EMPTY_VALUE;
		registers[R_STAK]--;
	}
}

void pop(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t mem;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			pop_r(reg, addr_mode, oft);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			addr_mode = opcode_info.opcode_args.m.addr_mode;
			oft = opcode_info.opcode_args.m.oft;
			pop_m(mem, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void peek(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t mem;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			peek_r(reg, addr_mode, oft);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			addr_mode = opcode_info.opcode_args.m.addr_mode;
			oft = opcode_info.opcode_args.m.oft;
			peek_r(mem, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void nop(opcode_info_t opcode_info) {
	switch(opcode_info.mode) {
		case OPC_MODE_NA:
			break;
		default:
			abort();
			break;
	}
}

void add_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] += registers[ registers[reg_src]+oft.offset_src ];
			else
				registers[reg_dst] += registers[ registers[reg_src] ];
			break;
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] += registers[reg_src];
			else
				registers[ registers[reg_dst] ] += registers[reg_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += registers[reg_src];
			break;
		default:
			abort();
			break;
	}
}

void add_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			if(oft.offset)
				registers[ registers[reg_dst]+oft.offset ] += imm_val;
			else
				registers[ registers[reg_dst] ] += imm_val;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += imm_val;
			break;
		default:
			abort();
			break;
	}
}


void add_mr(uint32_t mem_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] += memory[ memory[mem_src]+oft.offset_src ];
			else
				registers[reg_dst] += memory[ memory[mem_src] ];
			break;
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] += memory[mem_src];
			else
				registers[ registers[reg_dst] ] += memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += memory[mem_src];
			break;
		default:	
			abort();
			break;
	}
}

void sub_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] -= registers[ registers[reg_src]+oft.offset_src ];
			else
				registers[reg_dst] -= registers[ registers[reg_src] ];
			break;	
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] -= registers[reg_src];
			else
				registers[ registers[reg_dst] ] -= registers[reg_src];
			break;	
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= registers[reg_src];
			break;
		default:
			abort();
			break;
	}	
}

void sub_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			if(oft.offset)
				registers[ registers[reg_dst]+oft.offset ] -= imm_val;
			else
				registers[ registers[reg_dst] ] -= imm_val;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= imm_val;
			break;
		default:
			abort();
			break;
	}
}

void sub_mr(uint32_t mem_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] -= memory[ memory[mem_src]+oft.offset_src ];
			else
				registers[reg_dst] -= memory[ memory[mem_src] ];
			break;
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] -= memory[mem_src];
			else
				registers[ registers[reg_dst] ] -= memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= memory[mem_src];
			break;
		default:
			abort();
			break;
	}
}

void mov_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				// registers[ registers[reg_src]+oft.offset_src ] = registers[reg_dst];
				registers[reg_dst] = registers[ registers[reg_src]+oft.offset_src ];
			else
				registers[reg_dst] = registers[ registers[reg_src] ];
			break;	
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				// registers[reg_src] = registers[ registers[reg_dst]+oft.offset_dst ];
				registers[ registers[reg_dst]+oft.offset_dst ] = registers[reg_src];
			else
				// registers[reg_src] = registers[ registers[reg_dst] ];
				registers[ registers[reg_dst] ] = registers[reg_src];
			break;	
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = registers[reg_src];
			break;
		default:
			abort();
			break;
	}	
}

void mov_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			if(oft.offset)
				registers[ registers[reg_dst]+oft.offset ] = imm_val;
			else
				registers[ registers[reg_dst] ] = imm_val;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = imm_val;
			break;
		default:
			abort();
			break;
	}
}

void mov_mr(uint32_t mem_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] = memory[ memory[mem_src]+oft.offset_src ];
			else
				registers[reg_dst] = memory[ memory[mem_src] ];
			break;
		case ADDRMODE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] = memory[mem_src];
			else
				registers[ registers[reg_dst] ] = memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = memory[mem_src];
			break;
		default:	
			abort();
			break;
	}
}

void peek_r(REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			if(oft.offset)
				registers[ registers[reg_dst]+oft.offset ]  = registers[R_STAK];
			else
				registers[ registers[reg_dst] ]  = registers[R_STAK];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = registers[R_STAK];
			break;
		default:
			abort();
			break;
	}
}

void peek_m(uint32_t mem_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			if(oft.offset)
				memory[ memory[mem_dst]+oft.offset ]  = registers[R_STAK];
			else
				memory[ memory[mem_dst] ]  = registers[R_STAK];
			break;
		case ADDRMODE_DEFAULT:
			memory[mem_dst] = registers[R_STAK];
			break;
		default:
			abort();
			break;
	}
}

void call_r(REGISTER reg_src, ADDR_MODE addr_mode, addr_offset_t oft) {
	push_r(R_INST, addr_mode, oft);
	jmp_r(reg_src, addr_mode, oft);
}

void call_i(uint32_t imm_val, ADDR_MODE addr_mode, addr_offset_t oft) {
	push_i(R_INST, addr_mode, oft);
	jmp_i(imm_val, addr_mode, oft);
}

// CALL = (PUSH->IP) + (JMP x)
void call(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			call_r(reg, addr_mode, oft);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;	
			addr_mode = opcode_info.opcode_args.i.addr_mode;
			oft = opcode_info.opcode_args.i.oft;
			call_i(imm, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

void jmp_r(REGISTER reg_src, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			if(oft.offset)
				registers[ registers[R_INST]+oft.offset ] = registers[reg_src];
			else
				registers[ registers[R_INST] ] = registers[reg_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[R_INST] = registers[reg_src];
			break;
		default:
			abort();
			break;
	}

}

void jmp_i(uint32_t imm_val, ADDR_MODE addr_mode, addr_offset_t oft) {
	// TODO

	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			if(oft.offset)
				// registers[registers[R_INST]+oft.offset ] = imm_val;
				registers[ registers[R_INST]+oft.offset ] += imm_val;
			else
				// registers[ registers[R_INST] ] = imm_val;
				registers[R_INST] += imm_val;
			break;
		case ADDRMODE_DEFAULT:
			registers[R_INST] = imm_val;
			break;
		default:
			abort();
			break;
	}

}

void jmp(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;
	ADDR_MODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			jmp_r(reg, addr_mode, oft);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;
			addr_mode = opcode_info.opcode_args.i.addr_mode;
			oft = opcode_info.opcode_args.i.oft;
			jmp_i(imm, addr_mode, oft);
			break;
		default:
			abort();
			break;
	}
}

// RET = (POP->IP) + (SP++)
void ret(opcode_info_t opcode_info) {
	addr_offset_t oft;
	
	switch(opcode_info.mode) {
		case OPC_MODE_NA:
			oft.offset = 0;
			pop_r(R_INST, ADDRMODE_DEFAULT, oft);
			registers[R_STAK]--;
			break;
		default:
			abort();
			break;
	}
}

bool stack_empty() {
	return (registers[R_STAK] == EMPTY_VALUE) ? true : false;
}

bool stack_full() {
	return (registers[R_STAK] >= STACK_SIZE) ? true : false;
}

bool stack_ok() {
	return (registers[R_STAK] > EMPTY_VALUE && registers[R_STAK] < STACK_SIZE) ? true : false;
}

bool memory_full() {
	return true;
}
