#ifndef __ASM__
#define __ASM__

code_t code[] = {
	{ OPC_PUSH, { OPCMODE_R, .opcode_args.r={ .reg=R_BASE, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_MOV, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_STAK, .reg_dst=R_BASE } } },
	{ OPC_MOV, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_INST, .reg_dst=R_COM0 } } },
	{ OPC_MOV, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_COM0, .reg_dst=R_COM1 } } },
	{ OPC_NOP, { OPCMODE_NA } },
	{ OPC_NOP, { OPCMODE_NA } },
	{ OPC_CMP, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_COM0, .reg_dst=R_COM1 } } },
	{ OPC_JE, { OPCMODE_R, .opcode_args.r={ .reg=R_COM0 } } },
	{ OPC_PUSH, { OPCMODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPCMODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPCMODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPCMODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_MOV, { OPCMODE_I2R, .opcode_args.i2r={ .imm=0xa, .reg_dst=R_BASE, .addr_mode=ADDRMODE_INDIR, .oft=0x4 } } }, 
	{ OPC_PUSH, { OPCMODE_I, .opcode_args.i={ .imm=0x41, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_MOV, { OPCMODE_I2R, .opcode_args.i2r={ .imm=0x41, .reg_dst=R_COM0, .addr_mode=ADDRMODE_DEFAULT } } }, 
	{ OPC_MOV, { OPCMODE_I2R, .opcode_args.i2r={ .imm=0xfe, .reg_dst=R_COM1, .addr_mode=ADDRMODE_DEFAULT } } }, 
	{ OPC_CMP, { OPCMODE_R2R, .opcode_args.r2r={ .reg_src=R_COM1, .reg_dst=R_COM0, .addr_mode=ADDRMODE_DEFAULT } } },	
	{ OPC_POP, { OPCMODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_RET, { OPCMODE_NA, .opcode_args.na={} } },
};

registers[R_INST] = START_ADDR;
registers[R_BASE] = START_ADDR;
registers[R_CODS] = ARRLEN(code);



#endif
