#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "vm.h"

static stack_t stack[STACK_SIZE];
static mem_t memory[MEMORY_SIZE];
static reg_t registers[REG_NUM];

void print_stack() {
	int i;

	for(i = 0; i < STACK_SIZE-1 && i < PRINT_LIMIT; i++) {
		if(stack[i] != EMPTY_VALUE) {
			printf("| %4d | ", i+1);
		}
		else {
			puts("");
			break;
		}
	}	

	for(i = 0; i < STACK_SIZE-1 && i < PRINT_LIMIT; i++) {
		if(stack[i] != EMPTY_VALUE) {
			printf("| %4d | ", stack[i]);
		}
		else {
			puts("");
			break;
		}
	}	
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

void print_vm_info() {
	puts("");
	puts("[>] VM state");
	puts("[+] Registers:");

	if(registers[R_STAK] != EMPTY_VALUE) {
		printf("- Stack pointer: %#x\n", registers[R_STAK]);
	}
	else {
		printf("- Stack pointer: %#x (NO_VALUE)\n", registers[R_STAK]);
	}
	printf("- Base pointer: %#x\n", registers[R_BASE]);
	printf("- Instruction pointer: %#x\n", registers[R_INST]);
	printf("- Accumulator: %#x\n", registers[R_ACCU]);
	puts("[+] Memory:");
	printf("- Memory size: %u\n", MEMORY_SIZE);
	printf("[+] Stack (first %u units):\n", PRINT_LIMIT);
	print_stack();
	printf("[+] Memory (first %u units):\n", PRINT_LIMIT);
	print_memory();
	puts("");
}

void decode_opcode(code_t loc) {
	registers[R_INST]++;

	opcode_info_t opcode_info = loc.opcode_info;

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
		case OPC_PRT_OUT:
			break;
		default:
			break;
	}
}

void push(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;
	uint32_t mem;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			push_r(reg);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;
			push_i(imm);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			push_m(mem);
			break;
		default:
			break;
	}
}

void add(opcode_info_t opcode_info) {
	REGISTER reg_src;
	REGISTER reg_dst;
	uint32_t imm_val;
	uint32_t mem_src;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			add_rr(reg_src, reg_dst, oft);
			break;
		case OPC_MODE_I2R:
			imm_val = opcode_info.opcode_args.i2r.imm_val;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			add_ir(imm_val, reg_dst, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			add_mr(mem_src, reg_dst, oft);
			break;
		default:
			break;
	}
}

void sub(opcode_info_t opcode_info) {
	REGISTER reg_src;
	REGISTER reg_dst;
	uint32_t imm_val;
	uint32_t mem_src;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPC_MODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			sub_rr(reg_src, reg_dst, oft);
			break;
		case OPC_MODE_I2R:
			imm_val = opcode_info.opcode_args.i2r.imm_val;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			sub_ir(imm_val, reg_dst, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			sub_mr(mem_src, reg_dst, oft);
			break;
		default:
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
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			mov_ir(imm_val, reg_dst, addr_mode, oft);
			break;
		case OPC_MODE_M2R:
			mem_src = opcode_info.opcode_args.m2r.mem_src;
			reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			oft = opcode_info.opcode_args.m2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			mov_mr(mem_src, reg_dst, addr_mode, oft);
			break;
		default:
			break;
	}
}

void push_i(uint32_t imm) {
	if(!stack_full()) {	
		stack[++registers[R_STAK]] = imm;
	}
}

void push_m(uint32_t mem_addr) {
	if(mem_addr >= 0 && mem_addr < MEMORY_SIZE) {
		if(!stack_full()) {	
			stack[++registers[R_STAK]] = memory[mem_addr];
		}
	}	
}

void push_r(REGISTER reg) {
	if(reg != R_STAK) {
		stack[++registers[R_STAK]] = registers[reg];
	}
}

void pop_m(uint32_t mem_addr) {
	if(mem_addr >= 0 && mem_addr < MEMORY_SIZE) {
		if(!memory_full() && !stack_empty()) {	
			// stack[registers[R_STAK]--] = memory[mem_addr];
			stack[registers[R_STAK]] = memory[mem_addr];
			stack[registers[R_STAK]] = EMPTY_VALUE;
			registers[R_STAK]--;
		}
	}	
}

void pop_r(REGISTER reg) {
	if(reg != R_STAK && !stack_empty()) {
		// stack[registers[R_STAK]--] = registers[reg];
		stack[registers[R_STAK]] = registers[reg];
		stack[registers[R_STAK]] = EMPTY_VALUE;
		registers[R_STAK]--;
	}
}

void pop(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t mem;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			pop_r(reg);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			pop_m(mem);
			break;
		default:
			break;
	}
}

void peek(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t mem;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			peek_r(reg);
			break;
		case OPC_MODE_M:
			mem = opcode_info.opcode_args.m.mem;
			peek_m(mem);
			break;
		default:
			break;
	}
}

void nop(opcode_info_t opcode_info) {
	switch(opcode_info.mode) {
		case OPC_MODE_NA:
			break;
		default:
			break;
	}
}

void add_rr(REGISTER reg_src, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] += registers[reg_src];
}

void add_ir(uint32_t imm_val, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] += imm_val;
}

void add_mr(uint32_t mem_src, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] += memory[mem_src];
}

void sub_rr(REGISTER reg_src, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] -= registers[reg_src];
}

void sub_ir(uint32_t imm_val, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] -= imm_val;
}

void sub_mr(uint32_t mem_src, REGISTER reg_dst, addr_offset_t oft) {
	registers[reg_dst] -= memory[mem_src];
}

void mov_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRTYPE_INDIR_SRC:
			if(oft.offset_src)
				// registers[ registers[reg_src]+oft.offset_src ] = registers[reg_dst];
				registers[reg_dst] = registers[ registers[reg_src]+oft.offset_src ];
			else
				registers[reg_dst] = registers[ registers[reg_src] ];
			break;	
		case ADDRTYPE_INDIR_DST:
			if(oft.offset_dst)
				// registers[reg_src] = registers[ registers[reg_dst]+oft.offset_dst ];
				registers[ registers[reg_dst]+oft.offset_dst ] = registers[reg_src];
			else
				// registers[reg_src] = registers[ registers[reg_dst] ];
				registers[ registers[reg_dst] ] = registers[reg_src];
			break;	
		case ADDRTYPE_DEFAULT:
			registers[reg_dst] = registers[reg_src];
			break;
		default:
			break;
	}	
}

void mov_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRTYPE_INDIR:
			if(oft.offset)
				registers[ registers[reg_dst]+oft.offset ] = imm_val;
			else
				registers[ registers[reg_dst] ] = imm_val;
			break;
		case ADDRTYPE_DEFAULT:
			registers[reg_dst] = imm_val;
			break;
		default:
			break;
	}
}

void mov_mr(uint32_t mem_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRTYPE_INDIR_SRC:
			if(oft.offset_src)
				registers[reg_dst] = memory[ memory[mem_src]+oft.offset_src ];
			else
				registers[reg_dst] = memory[ memory[mem_src] ];
			break;
		case ADDRTYPE_INDIR_DST:
			if(oft.offset_dst)
				registers[ registers[reg_dst]+oft.offset_dst ] = memory[mem_src];
			else
				registers[ registers[reg_dst] ] = memory[mem_src];
			break;
		case ADDRTYPE_DEFAULT:
			registers[reg_dst] = memory[mem_src];
			break;
		default:	
			break;
	}
}

void peek_r(REGISTER reg_dst) {
	registers[reg_dst] = registers[R_STAK];
}

void peek_m(uint32_t mem_dst) {
	memory[mem_dst] = registers[R_STAK];
}
void call_r(REGISTER reg_src) {
	push_r(R_INST);
	jmp_r(reg_src);
}
void call_i(uint32_t imm_val) {
	push_r(R_INST);
	jmp_i(imm_val);
}

// CALL = (PUSH->IP) + (JMP x)
void call(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			call_r(reg);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;	
			call_i(imm);
			break;
		default:
			break;
	}
}

void jmp_r(REGISTER reg_src) {
	// TODO
	registers[R_INST] = registers[reg_src];
}

void jmp_i(uint32_t imm_val) {
	// TODO
	registers[R_INST] = imm_val;
}

void jmp(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;

	switch(opcode_info.mode) {
		case OPC_MODE_R:
			reg = opcode_info.opcode_args.r.reg;
			jmp_r(reg);
			break;
		case OPC_MODE_I:
			imm = opcode_info.opcode_args.i.imm;
			jmp_i(imm);
			break;
		default:
			break;
	}
}

// RET = (POP->IP) + (SP++)
void ret(opcode_info_t opcode_info) {
	switch(opcode_info.mode) {
		case OPC_MODE_NA:
			// ret 
			pop_r(R_INST);
			registers[R_STAK]++;
			break;
		default:
			break;
	}
}

bool stack_empty() {
	return (registers[R_STAK] == EMPTY_VALUE) ? true : false;
}

bool stack_full() {
	return (registers[R_STAK] == STACK_SIZE) ? true : false;
}

bool stack_ok() {
	return (registers[R_STAK] > EMPTY_VALUE && registers[R_STAK] < STACK_SIZE) ? true : false;
}

bool memory_full() {
	return true;
}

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

	// TODO tryby adresowań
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
		{ OPC_RET, { OPC_MODE_NA } },
	};

	for(int loc = 0; loc < ARRLEN(code); loc++) {
		decode_opcode(code[loc]);
		print_vm_info();
		getchar();
	}

  return 0;
}
