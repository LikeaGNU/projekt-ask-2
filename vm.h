#ifndef __CPU_H__
#define __CPU_H__

#include <stdint.h>
#include <stdbool.h>

#define STACK_SIZE 512
#define MEMORY_SIZE 4096
#define PRINT_LIMIT 64

#define REG_NUM 15
#define EMPTY_VALUE -1
#define START_ADDR 0

#define ARRLEN(arr) ((sizeof(arr)) / (sizeof(arr[0])))

typedef enum: uint32_t {
  R_BASE, /* Base */
  R_CNTR, /* Counter */
  R_DATA, /* Data */
  R_SRCE, /* Source */
  R_DEST, /* Destination */
  R_STAK, /* Stack Pointer */
  R_INST, /* Instruction Pointer */
  R_FLGS, /* Flags */
  R_ACCU, /* Accumulator */
	R_COM0, /* Common registers */
	R_COM1,
	R_COM2,
	R_COM3,
} REGISTER;

typedef enum {
  OPC_NOP,
  OPC_PUSH,
  OPC_POP,
  OPC_PEEK,
  OPC_ADD,
  OPC_SUB,
  OPC_CMP,
  OPC_JMP,
	OPC_MOV,
	OPC_PRT_OUT,
	OPC_CALL,
	OPC_RET,
} OPCODE;

typedef union addr_offset {
	uint32_t offset_src;	
	uint32_t offset_dst;	
	uint32_t offset;
} addr_offset_t;

typedef enum {
	ADDRMODE_DEFAULT,
	ADDRMODE_INDIR,
	ADDRMODE_INDIR_SRC,
	ADDRMODE_INDIR_DST,
} ADDR_MODE;

typedef enum {
	OPC_MODE_R2R, /* REGISTER-REGISTER */
	OPC_MODE_I2R, /* IMMEDIATE-REGISTER */
	OPC_MODE_M2R, /* MEMORY-REGISTER */
	OPC_MODE_R, // REGISTER
	OPC_MODE_M, // Memory
	OPC_MODE_I, // IMMEDIATE
	OPC_MODE_NA, // No args
} OPCODE_MODE;

typedef struct op_mode_rr {
	REGISTER reg_src;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_r2r_t;

typedef struct op_mode_ir {
	uint32_t imm_val;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_i2r_t;

typedef struct op_mode_mr {
	uint32_t mem_src;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_m2r_t;

typedef struct op_mode_m {
	uint32_t mem;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_m_t;

typedef struct op_mode_r {
	REGISTER reg;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_r_t;

typedef struct op_mode_i {
	uint32_t imm;
	addr_offset_t oft;
	ADDR_MODE addr_mode;
} opcode_i_t;

// No args
typedef struct op_mode_na {

} opcode_na_t;

typedef struct opcode_info {
	OPCODE_MODE mode;
	union opcode_args {
		opcode_r2r_t r2r;
		opcode_i2r_t i2r;	
		opcode_m2r_t m2r;
		opcode_m_t m;
		opcode_r_t r;
		opcode_i_t i;
		opcode_na_t na; /* No args */
	} opcode_args;
} opcode_info_t;

typedef struct code {
  OPCODE opcode;
	opcode_info_t opcode_info;
} code_t;

typedef uint32_t stack_t;
typedef uint32_t reg_t;
typedef uint32_t mem_t;

extern void mov_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void mov_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void mov_mr(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void mov(opcode_info_t opcode_info);

extern void add_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void add_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void add_mr(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void add(opcode_info_t opcode_info);

extern void sub_rr(REGISTER reg_src, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void sub_ir(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void sub_mr(uint32_t imm_val, REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void sub(opcode_info_t opcode_info);

extern void push_r(REGISTER reg, ADDR_MODE addr_mode, addr_offset_t oft);
extern void push_i(uint32_t imm_val, ADDR_MODE addr_mode, addr_offset_t oft);
extern void push_m(uint32_t mem_src, ADDR_MODE addr_mode, addr_offset_t oft);
extern void push(opcode_info_t opcode_info);

extern void pop_r(REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void pop_m(uint32_t mem_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void pop(opcode_info_t opcode_info);

extern void peek_r(REGISTER reg_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void peek_m(uint32_t mem_dst, ADDR_MODE addr_mode, addr_offset_t oft);
extern void peek(opcode_info_t opcode_info);

extern void call_r(REGISTER reg_src, ADDR_MODE addr_mode, addr_offset_t oft);
extern void call_i(uint32_t imm_val, ADDR_MODE addr_mode, addr_offset_t oft);
extern void call(opcode_info_t opcode_info);

extern void jmp_r(REGISTER reg_src, ADDR_MODE addr_mode, addr_offset_t oft);
extern void jmp_i(uint32_t imm_val, ADDR_MODE addr_mode, addr_offset_t oft);
extern void jmp(opcode_info_t opcode_info);

extern void ret(opcode_info_t opcode_info);
extern void nop(opcode_info_t opcode_info);

extern void decode_opcode(code_t loc);

extern void print_vm_info();
extern void print_stack();
extern void print_memory();
extern bool stack_empty();
extern bool stack_full();
extern bool stack_ok();
extern bool memory_full();

#endif
