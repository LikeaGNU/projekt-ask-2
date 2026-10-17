#include <stdio.h>
#include <stdlib.h>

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
  OPC_STACK_PUSH, /* Push value into the stack */
  OPC_STACK_POP, /* Pop last value from the top of the stack */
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

typedef enum {
  F_ZERO = (1 << 0), /* Zero flag */
  F_CARY = (1 << 1), /* Carry flag */
  F_EROR = (1 << 2), /* Error flag */
} FLAGS;

typedef char word_t;
typedef short int dword_t;
typedef int qword_t;

typedef enum {
  WORD_MAXLEN = sizeof(word_t),
  DWORD_MAXLEN = sizeof(dword_t),
  QWORD_MAXLEN = sizeof(qword_t)
} DTYPES_LEN;

typedef union data_blk {
  word_t sw;
  dword_t dw;
  qword_t qw;
} data_blk_t;

typedef struct stack_node {
  int some_data;
  struct stack_node* next;
} stack_node_t;

stack_node_t* stack_push(stack_node_t* top, int some_data);
int stack_pop(stack_node_t* top);
int stack_peek(stack_node_t* top);

int main(int argc, char** argv) {
  return 0;
}

