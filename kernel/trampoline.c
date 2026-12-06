#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

// does middle section of trampoline.S (in C)
void __attribute__((section("trampsec"))) uservec_c(uint64 trapframe_va) {
	struct trapframe* tf = (struct trapframe*) trapframe_va;
	w_tp(tf->kernel_hartid);
	sfence_vma();
	w_satp(tf->kernel_satp);
	sfence_vma();
	// jump to usertrap
  	((void (*)(void))tf->kernel_trap)();
}