#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "vm.h"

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
			{ OPC_CALL, { OPCMODE_I, .opcode_args.i={ .imm=START_ADDR } } },
			{ OPC_MOV, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_STAK, .reg_dst=R_BASE } } },
			{ OPC_PUSH, { OPCMODE_I2R, .opcode_args.i2r={ .imm=1, .reg_dst=R_STAK } } },
			{ OPC_PUSH, { OPCMODE_I2R, .opcode_args.i2r={ .imm=2, .reg_dst=R_STAK } } },
			{ OPC_PUSH, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU } } },
			{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_BASE } } },
		};

		#endif
	#endif
		
	while(registers[R_INST] < ARRLEN(code)) {
		if(registers[R_INST] == START_ADDR) {
			registers[R_FLGS] = 0;
		}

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

void print_registers() {
	puts("[+] Registers");
	printf("- R_BASE: %lx\n", registers[R_BASE]);	
	printf("- R_STAK: %lx\n", registers[R_STAK]);	
	printf("- R_INST: %lx\n", registers[R_INST]);	
	printf("- R_ACCU: %lx\n", registers[R_ACCU]);	
	printf("- R_FLGS: %lx\n", registers[R_FLGS]);	
	printf("- R_COM0: %lx\n", registers[R_COM0]);	
	printf("- R_COM1: %lx\n", registers[R_COM1]);	
	printf("- R_COM2: %lx\n", registers[R_COM2]);	
	printf("- R_COM3: %lx\n", registers[R_COM3]);	

	for(int i = 0; i < FLAGS_ENUM_LEN; i++) {
		printf(" - R_FLGS(%d): %d\n", i, CHECKBIT(registers[R_FLGS], i));
	}

/*
	printf("- R_CNTR: %lx\n", registers[R_CNTR]);	
	printf("- R_DATA: %lx\n", registers[R_DATA]);	
	printf("- R_SRCE: %lx\n", registers[R_SRCE]);	
	printf("- R_DEST: %lx\n", registers[R_DEST]);	
	printf("- R_CODS: %lx\n", registers[R_CODS]);	
	printf("- R_DATS: %lx\n", registers[R_DATS]);	
	printf("- R_STAS: %lx\n", registers[R_STAS]);	
*/
}

void print_vm_info(size_t code_len) {
	puts("");
	puts("[>] VM state");
	printf("- LOC: %#x\n", code_len); 

	print_registers();
	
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
		case OPC_JMP:
			jmp(opcode_info);
			break;
		case OPC_PRT_OUT:
			break;
		case OPC_RET:
			ret(opcode_info);
			break;	
		case OPC_CMP:
			cmp(opcode_info);
			break;
		case OPC_JE:
			je(opcode_info);
			break;
		case OPC_XOR:
			exor(opcode_info);
			break;
		default:
			err_invalid_instruction("decode_opcode", loc.opcode);
			abort();
			break;
	}
}

void push(opcode_info_t opcode_info) {
	REGISTER reg;
	ADDRMODE addr_mode;
	addr_offset_t oft;
	uint32_t imm;
	uint32_t mem;

	switch(opcode_info.mode) {
		case OPCMODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			push_r(reg, addr_mode, oft);
			break;
		case OPCMODE_I:
			imm = opcode_info.opcode_args.i.imm;
			addr_mode = opcode_info.opcode_args.i.addr_mode;
			oft = opcode_info.opcode_args.i.oft;
			push_i(imm, addr_mode, oft);
			break;
		case OPCMODE_M:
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
	uint32_t imm;
	uint32_t mem_src;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			add_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_I2R:
			imm = opcode_info.opcode_args.i2r.imm;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			add_ir(imm, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_M2R:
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
	uint32_t imm;
	uint32_t mem_src;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			sub_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_I2R:
			imm = opcode_info.opcode_args.i2r.imm;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			sub_ir(imm, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_M2R:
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
	uint32_t imm;
	uint32_t mem_src;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R2R:
			reg_src = opcode_info.opcode_args.r2r.reg_src;
			reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			oft = opcode_info.opcode_args.r2r.oft;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			mov_rr(reg_src, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_I2R:
			imm = opcode_info.opcode_args.i2r.imm;
			reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			oft = opcode_info.opcode_args.i2r.oft;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			mov_ir(imm, reg_dst, addr_mode, oft);
			break;
		case OPCMODE_M2R:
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

void push_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft) {
	bool stack_healthy = !stack_full();
	bool imm_ok = imm_valid(imm);

	if(!stack_healthy)
		err_stack_full("push_i");
	if(!imm_ok)
		err_imm_invalid("push_i", imm);
	
	if(stack_healthy && imm_ok) {	
		registers[R_STAK]++;
		stack[registers[R_STAK]] = imm;
	}
}

void push_m(uint32_t mem_addr, ADDRMODE addr_mode, addr_offset_t oft) {
	bool stack_healthy = !stack_full();

	if(!stack_healthy)
		err_stack_full("push_m");

	if(stack_healthy && memory_addr_valid(mem_addr)) {	
		registers[R_STAK]++;
		stack[registers[R_STAK]] = memory[mem_addr];
	}
}

void push_r(REGISTER reg, ADDRMODE addr_mode, addr_offset_t oft) {
	bool stack_healthy = !stack_full();
	bool reg_ok = register_exists(reg);

	if(!stack_healthy)
		err_stack_full("push_m");
	if(!reg_ok)
		err_reg_not_exists("push_m", reg);

	if(stack_healthy && reg_ok) {
		registers[R_STAK]++;
		stack[ registers[R_STAK] ] = registers[reg];
	}
}

void pop_m(uint32_t mem_addr, ADDRMODE addr_mode, addr_offset_t oft) {
	if(mem_addr >= 0 && mem_addr < MEMORY_SIZE) {
		if(!stack_empty()) {	
			stack[registers[R_STAK]] = memory[mem_addr];
			stack[registers[R_STAK]] = EMPTY_VALUE;
			registers[R_STAK]--;
		}
	}	
}

void pop_r(REGISTER reg, ADDRMODE addr_mode, addr_offset_t oft) {
	bool reg_valid = register_valid_for_wr(reg);
	bool stack_ok = !stack_empty();

	if(!reg_valid)
		err_reg_readonly("pop_r", reg);
	if(!stack_ok)
		err_stack_empty("pop_r");	

	if(reg_valid && stack_ok) {
		registers[reg] = stack[registers[R_STAK]];
		stack[registers[R_STAK]] = EMPTY_VALUE;
		registers[R_STAK]--;
	}
}

void pop(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t mem;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			pop_r(reg, addr_mode, oft);
			break;
		case OPCMODE_M:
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
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			peek_r(reg, addr_mode, oft);
			break;
		case OPCMODE_M:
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
		case OPCMODE_NA:
			break;
		default:
			abort();
			break;
	}
}

void add_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] += registers[ registers[reg_src]+oft.offset_src ];
			break;
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] += registers[reg_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += registers[reg_src];
			break;
		default:
			abort();
			break;
	}
}

void add_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			registers[ registers[reg_dst]+oft.offset ] += imm;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += imm;
			break;
		default:
			abort();
			break;
	}
}


void add_mr(uint32_t mem_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] += memory[ memory[mem_src]+oft.offset_src ];
			break;
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] += memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] += memory[mem_src];
			break;
		default:	
			abort();
			break;
	}
}

void sub_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] -= registers[ registers[reg_src]+oft.offset_src ];
			break;	
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] -= registers[reg_src];
			break;	
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= registers[reg_src];
			break;
		default:
			abort();
			break;
	}	
}

void sub_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			registers[ registers[reg_dst]+oft.offset ] += (int32_t) imm;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= (int32_t) imm;
			break;
		default:
			abort();
			break;
	}
}

void sub_mr(uint32_t mem_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] += (int32_t) memory[ memory[mem_src]+oft.offset_src ];
			break;
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] -= memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] -= memory[mem_src];
			break;
		default:
			abort();
			break;
	}
}

void mov_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] = registers[ registers[reg_src]+oft.offset_src ];
			break;	
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] = registers[reg_src];
			break;	
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = registers[reg_src];
			break;
		default:
			abort();
			break;
	}	
}

void mov_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:
			registers[ registers[reg_dst]+oft.offset ] = imm;
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = imm;
			break;
		default:
			abort();
			break;
	}
}

void mov_mr(uint32_t mem_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR_SRC:
			registers[reg_dst] = memory[ memory[mem_src]+oft.offset_src ];
			break;
		case ADDRMODE_INDIR_DST:
			registers[ registers[reg_dst]+oft.offset_dst ] = memory[mem_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = memory[mem_src];
			break;
		default:	
			abort();
			break;
	}
}

void peek_r(REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			registers[ registers[reg_dst]+oft.offset ]  = registers[R_STAK];
			break;
		case ADDRMODE_DEFAULT:
			registers[reg_dst] = registers[R_STAK];
			break;
		default:
			abort();
			break;
	}
}

void peek_m(uint32_t mem_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			memory[ memory[mem_dst]+oft.offset ]  = registers[R_STAK];
			break;
		case ADDRMODE_DEFAULT:
			memory[mem_dst] = registers[R_STAK];
			break;
		default:
			abort();
			break;
	}
}

void call_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft) {
	push_r(R_INST, addr_mode, oft);
	jmp_r(reg_src, addr_mode, oft);
}

void call_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft) {
	push_i(R_INST, addr_mode, oft);
	jmp_i(imm, addr_mode, oft);
}

// CALL = (PUSH->IP) + (JMP x)
void call(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			call_r(reg, addr_mode, oft);
			break;
		case OPCMODE_I:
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

void jmp_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft) {
	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			registers[ registers[R_INST]+oft.offset ] = registers[reg_src];
			break;
		case ADDRMODE_DEFAULT:
			registers[R_INST] = registers[reg_src];
			break;
		default:
			abort();
			break;
	}

}

void jmp_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft) {
	// TODO

	switch(addr_mode) {
		case ADDRMODE_INDIR:	
			registers[ registers[R_INST]+oft.offset ] += imm;
			break;
		case ADDRMODE_DEFAULT:
			registers[R_INST] = imm;
			break;
		default:
			abort();
			break;
	}

}

void jmp(opcode_info_t opcode_info) {
	REGISTER reg;
	uint32_t imm;
	ADDRMODE addr_mode;
	addr_offset_t oft;

	switch(opcode_info.mode) {
		case OPCMODE_R:
			reg = opcode_info.opcode_args.r.reg;
			addr_mode = opcode_info.opcode_args.r.addr_mode;
			oft = opcode_info.opcode_args.r.oft;
			jmp_r(reg, addr_mode, oft);
			break;
		case OPCMODE_I:
			imm = opcode_info.opcode_args.i.imm;
			addr_mode = opcode_info.opcode_args.i.addr_mode;
			oft = opcode_info.opcode_args.i.oft;
			jmp_i(imm, addr_mode, oft);
			break;
		default:
			puts("jmp");
			abort();
			break;
	}
}

// RET = (POP->IP) + (SP++)
void ret(opcode_info_t opcode_info) {
  bool stack_ok = !stack_empty();
	
	switch(opcode_info.mode) {
		case OPCMODE_NA:
			if(!stack_ok)
				err_stack_empty("pop_r"); 
			if(stack_ok) {
				registers[R_INST] = stack[registers[R_STAK]];
				stack[registers[R_STAK]] = EMPTY_VALUE;
				registers[R_STAK]--;
			}
			break;
		default:
			puts("jmp");
			abort();
			break;
	}
}


void cmp(opcode_info_t opcode_info) {
  REGISTER reg_src;
  REGISTER reg_dst;
	addr_offset_t oft;
	ADDRMODE addr_mode;
  uint32_t imm;
  uint32_t mem_src;
  uint32_t mem_dst;

  switch(opcode_info.mode) {
    case OPCMODE_R2R:
      reg_src = opcode_info.opcode_args.r2r.reg_src;
      reg_dst = opcode_info.opcode_args.r2r.reg_dst;
			addr_mode = opcode_info.opcode_args.r2r.addr_mode;
			oft = opcode_info.opcode_args.r2r.oft;
			cmp_rr(reg_src, reg_dst, addr_mode, oft);
      break;
    case OPCMODE_I2R:
      imm = opcode_info.opcode_args.i2r.imm;
      reg_dst = opcode_info.opcode_args.i2r.reg_dst;
			addr_mode = opcode_info.opcode_args.i2r.addr_mode;
			oft = opcode_info.opcode_args.i2r.oft;
			cmp_ir(imm, reg_dst, addr_mode, oft);
      break;
    case OPCMODE_M2R:
      mem_src = opcode_info.opcode_args.m2r.mem_src;
      reg_dst = opcode_info.opcode_args.m2r.reg_dst;
			addr_mode = opcode_info.opcode_args.m2r.addr_mode;
			oft = opcode_info.opcode_args.m2r.oft;
			cmp_mr(mem_src, reg_dst, addr_mode, oft);
      break;
    case OPCMODE_R2M:
			reg_src = opcode_info.opcode_args.r2m.reg_src;
			mem_dst = opcode_info.opcode_args.r2m.mem_dst;
			addr_mode = opcode_info.opcode_args.r2m.addr_mode;
			oft = opcode_info.opcode_args.r2m.oft;
			cmp_rm(reg_src, mem_dst, addr_mode, oft);
      break;
    default:
			abort();
      break;
  }
}

void cmp_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addrmode, addr_offset_t oft) {
	uint32_t res;
	uint64_t tmp;
	bool reg_src_exists = register_exists(reg_src);
	bool reg_dst_exists = register_exists(reg_dst);

	
	if(reg_src_exists && reg_dst_exists) {
		bool reg_indir_exists;
		REGISTER reg_indir;

		switch(addrmode) {
			case ADDRMODE_INDIR_SRC:
				reg_indir = registers[reg_src]+oft.offset;	
				reg_indir_exists = register_exists(reg_indir);

				if(reg_indir_exists) {
					res = registers[reg_indir] - registers[reg_dst];
					tmp = registers[reg_indir] - registers[reg_dst];
				}
				break;
			case ADDRMODE_INDIR_DST:
				reg_indir = registers[reg_dst]+oft.offset;	
				reg_indir_exists = register_exists(reg_indir);

				if(reg_indir_exists) {
					res = registers[reg_src] - registers[reg_indir];
					tmp = registers[reg_src] - registers[reg_indir];
				}

				break;
			case ADDRMODE_DEFAULT:
				res = registers[reg_src] - registers[reg_dst];
				tmp = registers[reg_src] - registers[reg_dst];

				
				break;
			default:
				puts("cmp_rr");
				abort();
				break;
		}
		printf("Wartość res = %d (sign), %u\n", (int32_t) res, (uint32_t) res);

		if(res == 0) {
			SETBIT(registers[R_FLGS], F_ZERO);
		}
		else {
			CLRBIT(registers[R_FLGS], F_ZERO);
		}

		if(res < 0) {
			SETBIT(registers[R_FLGS], F_SIGN);
		}
		else {
			CLRBIT(registers[R_FLGS], F_SIGN);
		}

		if(tmp > INT32_MAX || tmp < INT32_MIN) {
			SETBIT(registers[R_FLGS], F_OFLW);
			SETBIT(registers[R_FLGS], F_CARY);
		}
		else {
			CLRBIT(registers[R_FLGS], F_OFLW);
			CLRBIT(registers[R_FLGS], F_CARY);
		}
		
		if(CHECKPAR(res)) {
			SETBIT(registers[R_FLGS], F_PARY);
		}
		else {
			CLRBIT(registers[R_FLGS], F_PARY);
		}
	}
}

// TODO Trzeba uzupełnić
void cmp_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addrmode, addr_offset_t oft) {

}

// TODO Trzeba uzupełnić
void cmp_mr(uint32_t mem_src, REGISTER reg_dst, ADDRMODE addrmode, addr_offset_t oft) {

}

// TODO Trzeba uzupełnić
void cmp_rm(REGISTER reg_dst, uint32_t mem_dst, ADDRMODE addrmode, addr_offset_t oft) {

}

void je(opcode_info_t opcode_info) {
  REGISTER reg;
  addr_offset_t oft;
  ADDRMODE addr_mode;
  uint32_t imm;

  switch(opcode_info.mode) {
    case OPCMODE_I:
      imm = opcode_info.opcode_args.i.imm;
      addr_mode = opcode_info.opcode_args.i.addr_mode;
      oft = opcode_info.opcode_args.i.oft;
      je_i(imm, addr_mode, oft);
      break;
    case OPCMODE_R:
      reg = opcode_info.opcode_args.r.reg;
      addr_mode = opcode_info.opcode_args.r.addr_mode;
      oft = opcode_info.opcode_args.r.oft;
      je_r(reg, addr_mode, oft);
      break;
   default:
      abort();
      break;
  }
}

void je_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft) {
	bool equal = CHECKBIT(registers[R_FLGS], F_ZERO);
	bool instptr_ok = ((imm >= 0) && (imm < registers[R_CODS]));

	if(!instptr_ok)
		err_invalid_instptr("je_i", imm);

	if(equal && instptr_ok) {
		jmp_i(imm, ADDRMODE_DEFAULT, oft);
	}
}

void je_r(REGISTER reg, ADDRMODE addr_mode, addr_offset_t oft) {
	bool equal = CHECKBIT(registers[R_FLGS], F_ZERO);
	bool instptr_ok;
	bool reg_exists;

	switch(addr_mode) {
		case ADDRMODE_INDIR:
			reg_exists = register_exists(reg);
			bool reg_indir_exists = register_exists(registers[reg]+oft.offset);

			if(reg_indir_exists)
				instptr_ok = ((registers[ registers[reg]+oft.offset ] >= 0) && (registers[ registers[reg]+oft.offset ] < registers[R_CODS]));
			else
				exit(0);
			
			if(reg_exists && reg_indir_exists && equal && instptr_ok) {
				jmp_r(reg, ADDRMODE_INDIR, oft);
			}
			if(!instptr_ok)
				err_invalid_instptr("je_r", reg);
			
			break;
		case ADDRMODE_DEFAULT:
			reg_exists = register_exists(reg);

			if(reg_exists) {
				instptr_ok = ((registers[reg] >= 0) && (registers[reg] < registers[R_CODS]));
				if(instptr_ok && equal)
					jmp_i(registers[reg], ADDRMODE_DEFAULT, oft);
				if(!instptr_ok)
					err_invalid_instptr("je_r", registers[reg]);
			}
			break;
		default:
			puts("je_r");
			abort();
			break;
	}
}




bool stack_ptr_valid() {
	return (registers[R_STAK] >= -1 && registers[R_STAK] <= STACK_SIZE);
}

bool stack_empty() {
	return (registers[R_STAK] == EMPTY_VALUE);
}

bool stack_full() {
	return ((registers[R_STAK] >= STACK_SIZE) && (registers[R_STAK] != EMPTY_VALUE));
}

bool stack_ok() {
	return ((!stack_empty()) && (!stack_full()));
}

bool memory_addr_valid(uint32_t addr) {
	return (addr >= 0 && addr < MEMORY_SIZE);
}

bool register_exists(REGISTER reg) {
	return ((reg >= 0) && (reg <= REGISTER_ENUM_LEN));
}

bool register_valid_for_wr(REGISTER reg) {
	bool reg_exists = register_exists(reg);
	bool reg_wr = false;

	if(reg_exists) {
		switch(reg) {
			case R_INST:
			case R_STAK:
			case R_CODS:
			case R_STAS:
			case R_DATS:
			case R_FLGS:
				reg_wr = false;
				break;
			default:
				reg_wr = true;
				break;
		}
	}

	return (reg_exists && reg_wr);
}

void exor_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {
	bool reg_src_exists = register_exists(reg_src);
	bool reg_dst_exists = register_exists(reg_dst);
	REGISTER reg_indir;

	if(reg_src_exists && reg_dst_exists) {
		switch(addr_mode) {
			case ADDRMODE_INDIR_SRC:
				reg_indir = registers[reg_src]+oft.offset_src;

				if(register_valid_for_wr(reg_indir)) {
					registers[reg_indir] ^= registers[reg_src];	

					if(registers[reg_indir] == 0)
						SETBIT(registers[R_FLGS], F_ZERO);
					else
						CLRBIT(registers[R_FLGS], F_ZERO);

					if(registers[reg_indir] < 0)
						SETBIT(registers[R_FLGS], F_SIGN);
					else
						CLRBIT(registers[R_FLGS], F_SIGN);

					CLRBIT(registers[R_FLGS], F_CARY);
					CLRBIT(registers[R_FLGS], F_PARY);
					CLRBIT(registers[R_FLGS], F_OFLW);
				}

				break;
			case ADDRMODE_INDIR_DST:
				reg_indir = registers[reg_src]+oft.offset_src;

				if(register_valid_for_wr(reg_indir)) {
					registers[reg_dst] ^= registers[reg_indir];	

					if(registers[reg_dst] == 0)
						SETBIT(registers[R_FLGS], F_ZERO);
					else
						CLRBIT(registers[R_FLGS], F_ZERO);

					if(registers[reg_dst] < 0)
						SETBIT(registers[R_FLGS], F_SIGN);
					else
						CLRBIT(registers[R_FLGS], F_SIGN);

					CLRBIT(registers[R_FLGS], F_CARY);
					CLRBIT(registers[R_FLGS], F_PARY);
					CLRBIT(registers[R_FLGS], F_OFLW);
				}


				break;
			case ADDRMODE_DEFAULT:
				bool reg_dst_writable = register_valid_for_wr(reg_dst);
		
				if(reg_dst_writable) {
					registers[reg_dst] ^= registers[reg_src];

					if(registers[reg_dst] == 0)
						SETBIT(registers[R_FLGS], F_ZERO);
					else
						CLRBIT(registers[R_FLGS], F_ZERO);

					if(registers[reg_dst] < 0)
						SETBIT(registers[R_FLGS], F_SIGN);
					else
						CLRBIT(registers[R_FLGS], F_SIGN);

					CLRBIT(registers[R_FLGS], F_CARY);
					CLRBIT(registers[R_FLGS], F_PARY);
					CLRBIT(registers[R_FLGS], F_OFLW);
				}
				break;
			default:
				abort();
				break;
		}
	}
}
void exor_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {

}
void exor_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft) {

}

void exor(opcode_info_t opcode_info) {
  REGISTER reg_src;
  REGISTER reg_dst;
  uint32_t imm;
  uint32_t mem_src;
  ADDRMODE addr_mode;
  addr_offset_t oft;

  switch(opcode_info.mode) {
    case OPCMODE_R2R:
      reg_src = opcode_info.opcode_args.r2r.reg_src;
      reg_dst = opcode_info.opcode_args.r2r.reg_dst;
      oft = opcode_info.opcode_args.r2r.oft;
      addr_mode = opcode_info.opcode_args.r2r.addr_mode;
      exor_rr(reg_src, reg_dst, addr_mode, oft);
      break;
    case OPCMODE_I2R:
      imm = opcode_info.opcode_args.i2r.imm;
      reg_dst = opcode_info.opcode_args.i2r.reg_dst;
      oft = opcode_info.opcode_args.i2r.oft;
      addr_mode = opcode_info.opcode_args.i2r.addr_mode;
      exor_ir(imm, reg_dst, addr_mode, oft);
      break;
    case OPCMODE_M2R:
      mem_src = opcode_info.opcode_args.m2r.mem_src;
      reg_dst = opcode_info.opcode_args.m2r.reg_dst;
      oft = opcode_info.opcode_args.m2r.oft;
      addr_mode = opcode_info.opcode_args.m2r.addr_mode;
      exor_mr(mem_src, reg_dst, addr_mode, oft);
      break;
    default:
      abort();
      break;
  }

}

bool memory_full() {
	return true;
}

bool imm_valid(uint32_t imm) {
	return (imm != EMPTY_VALUE);
}

void err_reg_readonly(const char* fun, REGISTER reg)  {
	fprintf(stderr, "[%s] Rejestr %d jest tylko do odczytu!\n", fun, reg);
	exit(0);
}

void err_reg_not_exists(const char* fun, REGISTER reg) {
	fprintf(stderr, "[%s] Rejestr %d nie istnieje!\n", fun, reg);
	exit(0);
}

void err_stack_empty(const char* fun) {
	fprintf(stderr, "[%s] Stos jest pusty!\n", fun);
	exit(0);
}

void err_stack_full(const char* fun) {
	fprintf(stderr, "[%s] Stos jest pełny!\n", fun);
	exit(0);
}

void err_imm_invalid(const char* fun, uint32_t imm) {
	fprintf(stderr, "[%s] Wartość %u jest nieprawidłowa!\n", fun, imm);
	exit(0);
}

void err_addrmode_invalid(const char* fun, ADDRMODE addrmode) {
	fprintf(stderr, "[%s] Tryb adresowania %d jest niepoprawny!\n", fun, addrmode);
	exit(0);
}

void err_stackptr_invalid(const char* fun, uint32_t stackptr) {
	fprintf(stderr, "[%s] Wskaźnik stosu wskazuje w złe miejsce: %d!\n", fun, stackptr);
	exit(0);
}

void err_invalid_instruction(const char* fun, OPC opcode) {
	fprintf(stderr, "[%s] Niepoprawna instrukcja: %d\n", fun, opcode);
	exit(0);
}

void err_invalid_instptr(const char* fun, uint32_t imm) {
	fprintf(stderr, "[%s] Niepoprawna wartość wskaźnika instrukcji: %d!\n", fun, imm);
	exit(0);
}
