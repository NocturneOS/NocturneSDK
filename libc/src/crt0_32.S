.extern main
.extern exit
.extern __libc_init_array

.text
.globl	_start
.type	_start, @function
_start:
	# Save the original stack pointer because we need to align it before
	# calling C code (constructors), which would lose the argument layout.
	mov %esp, %ebp

	# The kernel pushes ARGC, ARGV and ENVP at the top of the stack:
	# [esp] = argc, [esp+4] = argv, [esp+8] = envp.
	#
	# Kernel word-aligns the initial stack, so enforce the 16-byte alignment required by the i386 ABI,
	# then call the C/C++ static constructors.
	# NOTE: The kernel already aligns the stack by 16.
	# NOTE: KEEP THIS CODE, it's a defensive case if something goes wrong.
	and $-16, %esp
	call __libc_init_array

	mov (%ebp), %eax
	mov 4(%ebp), %ecx
	mov 8(%ebp), %edx

	sub $4, %esp         # padding, keeps the call site 16-byte aligned
	push %edx            # envp
	push %ecx            # argv
	push %eax            # argc
	call main

	# esp points at the argc slot here and is 16-byte aligned, so reuse
	# it as exit()'s cdecl argument.
	mov %eax, (%esp)
	call exit

	ud2

.size _start, . - _start
.section .note.GNU-stack,"",@progbits
