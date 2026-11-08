#ifndef __CPU_H__
#define __CPU_H__

#include <stdint.h>
#include <stdbool.h>

#define STACK_SIZE 512
#define MEMORY_SIZE 4096
#define PRINT_LIMIT 64

#define REG_NUM REGISTER_ENUM_LEN
#define EMPTY_VALUE -1
#define START_ADDR 0

#define ARRLEN(arr) ((sizeof(arr)) / (sizeof(arr[0])))
#define CHECKBIT(var, pos) ((var) & (1 << (pos)))
#define CHECKPAR(var) (!(((var) & 1)))
#define FLIPBIT(var, pos) (var = ((var) ^ (1 << (pos))))
#define SETBIT(var, pos) (var = ((var) | (1 << (pos))))
#define CLRBIT(var, pos) (var = ((var) & ~(1 << (pos))))

typedef enum: uint32_t {
  R_STAK, // STACK POINTER (esp)
  R_BASE, // BASE POINTER (ebp)
  R_CNTR, // COUNTER (ecx)
  R_DATA, // DATA (edx)
  R_ACCU, // ACCUMULATOR (eax)
  R_SRCE, // SOURCE (esi)
  R_DEST, // DESTINATION (edi)
  R_INST, // INSTRUCTION POINTER (eip)
	R_CODS, // CODE SEGMENT (cs)
	R_DATS, // DATA SEGMENT (ds)
	R_STAS, // STACK SEGMENT (ss)
	R_COM0, // COMMON0
	R_COM1, // COMMON1
	R_COM2, // COMMON2
	R_COM3, // COMMON3
  R_FLGS, // FLAG REGISTER

	REGISTER_ENUM_LEN,
} REGISTER;

typedef enum {
	F_ZERO, // ZERO
	F_CARY, // CARRY
	F_PARY, // PARITY
	F_OFLW, // OVERFLOW
	F_SIGN, // SIGN

	FLAGS_ENUM_LEN,
} FLAGS;

typedef enum {
  OPC_NOP, // NO OPERATION
  OPC_PUSH, // PUSH ONTO STACK
  OPC_POP, // POP FROM STACK
  OPC_PEEK, // GET TOP VALUE
  OPC_ADD, // ADD
  OPC_SUB, // SUBSTRACT
  OPC_CMP, // COMPARE
  OPC_JMP, // JUMP
	OPC_JE, // JUMP IF EQUAL
	OPC_JNE, // JUMP IF NOT EQUAL
	OPC_JG, // JUMP IF GREATER
	OPC_JL, // JUMP IF LOWER
	OPC_JGE, // JUMP IF GREATER OR EQUAL
	OPC_JLE, // JUMP IF LOWER OR EQUAL
	OPC_JZ, // JUMP IF ZERO
	OPC_MOV, // COPY
	OPC_PRT_OUT, // PRINT TO STDOUT
	OPC_CALL, // 
	OPC_RET, // RETURN FROM PROCEDURE
	OPC_XOR,
	OPC_LEAV, // LEAVE


	AUX_LABEL, // LABEL FOR JE etc.

	OPC_ENUM_LEN,
} OPC;

typedef union addr_offset {
	int32_t offset_src;	
	int32_t offset_dst;	
	int32_t offset; // FOR ONLY ONE ARG
} addr_offset_t;

typedef enum {
	ADDRMODE_DEFAULT, // DIRECT
	ADDRMODE_INDIR, // INDIRECT (FOR ONLY ONE ARG)
	ADDRMODE_INDIR_SRC, // INDIRECT SOURCE
	ADDRMODE_INDIR_DST, // INDIRECT DESTINATION

	ADDRMODE_ENUM_LEN,
} ADDRMODE;

typedef enum {
	OPCMODE_R2R, // REGISTER-REGISTER
	OPCMODE_I2R, // IMMEDIATE-REGISTER
	OPCMODE_M2R, // MEMORY-REGISTER
	OPCMODE_R2M, // MEMORY-REGISTER
	OPCMODE_R, // REGISTER
	OPCMODE_M, // MEMORY
	OPCMODE_I, // IMMEDIATE
	OPCMODE_NA, // NO ARGS

	OPCMODE_ENUM_LEN,
} OPCMODE;

typedef struct op_mode_rr {
	REGISTER reg_src;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_r2r_t;

typedef struct op_mode_ir {
	uint32_t imm;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_i2r_t;

typedef struct op_mode_mr {
	uint32_t mem_src;
	REGISTER reg_dst;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_m2r_t;

typedef struct op_mode_rm {
	REGISTER reg_src;
	uint32_t mem_dst;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_r2m_t;


typedef struct op_mode_m {
	uint32_t mem;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_m_t;

typedef struct op_mode_r {
	REGISTER reg;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_r_t;

typedef struct op_mode_i {
	uint32_t imm;
	addr_offset_t oft;
	ADDRMODE addr_mode;
} opcode_i_t;

// No args
typedef struct op_mode_na {

} opcode_na_t;

typedef union opcode_args {
	opcode_r2r_t r2r; // REGISTER-REGISTER
	opcode_i2r_t i2r;	// IMMEDIATE-REGISTER
	opcode_m2r_t m2r; // MEMORY-REGISTER
	opcode_r2m_t r2m; // REGISTER-MEMORY
	opcode_m_t m; // MEMORY
	opcode_r_t r; // MEMORY
	opcode_i_t i; // IMMEDIATE
	opcode_na_t na; // NO ARGS
} opcode_args_t;

typedef struct opcode_info {
	OPCMODE mode;
	opcode_args_t opcode_args;
} opcode_info_t;

typedef struct code {
  OPC opcode;
	opcode_info_t opcode_info;
} code_t;

typedef uint32_t stack_t;
typedef uint32_t reg_t;
typedef uint32_t mem_t;
typedef int8_t imm_t;

typedef imm_t word_t;

// MOV
extern void mov_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void mov_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void mov_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void mov(opcode_info_t opcode_info);

// ADD
extern void add_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void add_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void add_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void add(opcode_info_t opcode_info);

// SUB
extern void sub_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void sub_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void sub_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void sub(opcode_info_t opcode_info);

// XOR
extern void exor_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void exor_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void exor_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void exor(opcode_info_t opcode_info);

// CMP
extern void cmp_rr(REGISTER reg_src, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void cmp_ir(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void cmp_mr(uint32_t imm, REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void cmp_rm(REGISTER reg_src, uint32_t mem_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void cmp(opcode_info_t opcode_info);

// PUSH
extern void push_r(REGISTER reg, ADDRMODE addr_mode, addr_offset_t oft);
extern void push_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void push_m(uint32_t mem_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void push(opcode_info_t opcode_info);

// POP
extern void pop_r(REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void pop_m(uint32_t mem_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void pop(opcode_info_t opcode_info);

// PEEK
extern void peek_r(REGISTER reg_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void peek_m(uint32_t mem_dst, ADDRMODE addr_mode, addr_offset_t oft);
extern void peek(opcode_info_t opcode_info);

// CALL
extern void call_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void call_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void call(opcode_info_t opcode_info);

// JUMP
extern void jmp_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jmp_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jmp(opcode_info_t opcode_info);
extern void jne_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jne_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jne(opcode_info_t opcode_info);
extern void je_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void je_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void je(opcode_info_t opcode_info);
extern void jne_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jne_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jne(opcode_info_t opcode_info);
extern void jg_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jg_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jg(opcode_info_t opcode_info);
extern void jl_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jl_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jl(opcode_info_t opcode_info);
extern void jz_r(REGISTER reg_src, ADDRMODE addr_mode, addr_offset_t oft);
extern void jz_i(uint32_t imm, ADDRMODE addr_mode, addr_offset_t oft);
extern void jz(opcode_info_t opcode_info);

// LEAVE
extern void leave(opcode_info_t opcode_info);

// RET
extern void ret(opcode_info_t opcode_info);

// NOP
extern void nop(opcode_info_t opcode_info);

// FETCH-DECODE-EXECUTE
extern void decode_opcode(code_t loc);

// DEBUG & ERR
extern void print_vm_info();
extern void print_stack();
extern void print_memory();
extern void err_reg_readonly(const char* fun, REGISTER reg);
extern void err_reg_not_exists(const char* fun, REGISTER reg);
extern void err_stack_empty(const char* fun);
extern void err_stack_full(const char* fun);
extern void err_imm_invalid(const char* fun, uint32_t imm);
extern void err_addrmode_invalid(const char* fun, ADDRMODE addrmode);
extern void err_stackptr_invalid(const char* fun, uint32_t stackptr);
extern void err_invalid_instruction(const char* fun, OPC opcode);
extern void err_invalid_instptr(const char* fun, uint32_t imm);

// AUXILIARY
extern bool stack_empty();
extern bool stack_full();
extern bool stack_ok();
extern bool memory_full();
extern bool stack_ptr_valid();
extern bool register_exists(REGISTER reg);
extern bool register_valid_for_wr(REGISTER reg);
extern bool memory_addr_valid(uint32_t mem_addr);
extern bool imm_valid(uint32_t imm);


#endif
