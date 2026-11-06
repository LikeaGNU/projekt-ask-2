#ifndef __ASM__
#define __ASM__

registers[R_INST] = START_ADDR;
registers[R_BASE] = START_ADDR;

code_t code[] = {
	{ OPC_PUSH, { OPC_MODE_R, .opcode_args.r={ .reg=R_BASE, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_MOV, { OPC_MODE_R2R, .opcode_args.r2r={ .reg_src=R_STAK, .reg_dst=R_BASE } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=0xff, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_ADD, { OPC_MODE_I2R, .opcode_args.i2r={ .imm_val=0x10, .reg_dst=R_STAK, .addr_mode=ADDRMODE_DEFAULT } } },
	{ OPC_MOV, { OPC_MODE_I2R, .opcode_args.i2r={ .imm_val=0xa, .reg_dst=R_BASE, .addr_mode=ADDRMODE_INDIR, .oft=0x4 } } }, 
	{ OPC_RET, { OPC_MODE_NA, .opcode_args.na={} } },
};

#endif
