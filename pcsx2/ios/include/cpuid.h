#pragma once
static inline int __get_cpuid(unsigned int, unsigned int *eax, unsigned int *ebx, unsigned int *ecx, unsigned int *edx) {
*eax = *ebx = *ecx = *edx = 0;
return 0;
}
