#ifndef __ASM__
#define __ASM__

code_t code[] = {
	{ OPC_MOV, { OPC_MODE_R2R, .opcode_args.r2r={ .reg_src=R_STAK, .reg_dst=R_BASE } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=1, } } },
	{ OPC_PUSH, { OPC_MODE_I, .opcode_args.i={ .imm=2, } } },
	{ OPC_PUSH, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_ACCU } } },
	{ OPC_POP, { OPC_MODE_R, .opcode_args.r={ .reg=R_BASE } } },
	{ OPC_RET, { OPC_MODE_NA } },
};

#endif
