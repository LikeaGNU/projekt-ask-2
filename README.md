# Pisanie maszyny wirtualnej (ASK2)

## Research

- [Write Your Own Virtual Machine](https://www.jmeiners.com/lc3-vm/)
- [Source code](https://github.com/justinmeiners/lc3-vm)
- [Coding a Virtual CPU in C (YT)](https://www.youtube.com/watch?v=1fow3IEq0b0)
- [A Virtual Machine](https://craftinginterpreters.com/a-virtual-machine.html)
- [Building a stack based VM](https://dev.to/jimsy/building-a-stack-based-virtual-machine-5gkd)
- [Writing a simple VM in less than 125 lines of C](https://www.andreinc.net/2021/12/01/writing-a-simple-vm-in-less-than-125-lines-of-c/)
- [Let’s write a Virtual Machine with it’s own instructions. Pt-1.](https://caiocozza-art.medium.com/lets-write-a-virtual-machine-with-it-s-own-instructions-pt-1-c7e46f4a6611)
- [🔎 Creating a VM for fun - Part 1: ASM](https://0xninja.fr/posts/assembly-vm/)
- [RISC-V from Scratch: Building a Virtual Machine](https://catcoding.me/p/riscv-vm/)
- [Building a Virtual Machine in C - Basic Instruction Set (YT)](https://www.youtube.com/watch?v=OjaAToVkoTw)
- [Coding a Virtual Machine from scratch in C (YT)](https://youtu.be/63juhla0ntE)
- [How to Build a Virtual Machine (YT)](https://youtu.be/OjaAToVkoTw)

## Wzorcowy assembler

```
0000000000001129 <main>:
    1129:	f3 0f 1e fa          	endbr64
    112d:	55                   	push   rbp
    112e:	48 89 e5             	mov    rbp,rsp
    1131:	c7 45 f4 01 00 00 00 	mov    DWORD PTR [rbp-0xc],0x1
    1138:	c7 45 f8 02 00 00 00 	mov    DWORD PTR [rbp-0x8],0x2
    113f:	8b 55 f4             	mov    edx,DWORD PTR [rbp-0xc]
    1142:	8b 45 f8             	mov    eax,DWORD PTR [rbp-0x8]
    1145:	01 d0                	add    eax,edx
    1147:	89 45 fc             	mov    DWORD PTR [rbp-0x4],eax
    114a:	b8 00 00 00 00       	mov    eax,0x0
    114f:	5d                   	pop    rbp
    1150:	c3                   	ret
```
