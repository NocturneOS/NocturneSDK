#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef size_t jmp_buf[6]; // Registers: ebx, ebp, esi, edi, esp, eip

extern int setjmp(jmp_buf env);
extern void longjmp(jmp_buf env, int val);

#ifdef __cplusplus
}
#endif
