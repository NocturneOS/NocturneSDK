.extern main
.extern exit
.extern __libc_init_array

.text
.globl	_start
.type	_start, @function
_start:
	# Save the original stack pointer because we need to align it before
	# calling C code (constructors), which would lose the argument layout.
	mov %rsp, %rbp

	# The kernel only word-aligns the initial stack, so enforce the
	# 16-byte alignment required by the SysV ABI before calling C code.
	# NOTE: The kernel already aligns the stack by 16.
	# NOTE: KEEP THIS CODE, it's a defensive case if something goes wrong.
	and $-16, %rsp
	call __libc_init_array

	mov (%rbp), %rdi     # argc
	mov 8(%rbp), %rsi    # argv
	mov 16(%rbp), %rdx   # envp

	call main
	
	# Exit
	movl %eax, %edi

	call exit

.size _start, . - _start
.section .note.GNU-stack,"",@progbits
