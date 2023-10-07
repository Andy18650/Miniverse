	.file	"testground.c"
	.text
	.def	time;	.scl	3;	.type	32;	.endef
	.seh_proc	time
time:
	pushq	%rbp
	.seh_pushreg	%rbp
	movq	%rsp, %rbp
	.seh_setframe	%rbp, 0
	subq	$32, %rsp
	.seh_stackalloc	32
	.seh_endprologue
	movq	%rcx, 16(%rbp)
	movq	16(%rbp), %rax
	movq	%rax, %rcx
	movq	__imp__time64(%rip), %rax
	call	*%rax
	addq	$32, %rsp
	popq	%rbp
	ret
	.seh_endproc
	.def	__main;	.scl	2;	.type	32;	.endef
	.globl	main
	.def	main;	.scl	2;	.type	32;	.endef
	.seh_proc	main
main:
	pushq	%rbp
	.seh_pushreg	%rbp
	movq	%rsp, %rbp
	.seh_setframe	%rbp, 0
	subq	$32, %rsp
	.seh_stackalloc	32
	.seh_endprologue
	call	__main
	movl	$0, %eax
	addq	$32, %rsp
	popq	%rbp
	ret
	.seh_endproc
	.globl	blocks
	.bss
	.align 32
blocks:
	.space 16777216
	.section .rdata,"dr"
.LC0:
	.ascii "hello\0"
.LC1:
	.ascii "counter: %d\12\0"
	.text
	.globl	test
	.def	test;	.scl	2;	.type	32;	.endef
	.seh_proc	test
test:
	pushq	%rbp
	.seh_pushreg	%rbp
	movq	%rsp, %rbp
	.seh_setframe	%rbp, 0
	subq	$48, %rsp
	.seh_stackalloc	48
	.seh_endprologue
	movl	$0, %ecx
	call	srand
	leaq	.LC0(%rip), %rax
	movq	%rax, %rcx
	call	puts
	movl	$0, -4(%rbp)
	movl	$0, -8(%rbp)
	jmp	.L6
.L8:
	call	rand
	movb	%al, -9(%rbp)
	call	rand
	movb	%al, -10(%rbp)
	call	rand
	movb	%al, -11(%rbp)
	movzbl	-9(%rbp), %eax
	sall	$8, %eax
	movl	%eax, %edx
	movzbl	-10(%rbp), %eax
	addl	%edx, %eax
	sall	$8, %eax
	movl	%eax, %edx
	movzbl	-11(%rbp), %eax
	addl	%edx, %eax
	movl	%eax, %edx
	leaq	blocks(%rip), %rax
	movzbl	(%rdx,%rax), %eax
	movb	%al, -12(%rbp)
	movl	$0, %ecx
	call	time
	movq	%rax, %rdx
	movq	currentTime.0(%rip), %rax
	cmpq	%rax, %rdx
	je	.L7
	movl	$0, %ecx
	call	time
	movq	%rax, currentTime.0(%rip)
	movl	-8(%rbp), %eax
	subl	-4(%rbp), %eax
	movl	%eax, %edx
	leaq	.LC1(%rip), %rax
	movq	%rax, %rcx
	call	printf
	movl	-8(%rbp), %eax
	movl	%eax, -4(%rbp)
.L7:
	addl	$1, -8(%rbp)
.L6:
	cmpl	$499999999, -8(%rbp)
	jle	.L8
	nop
	nop
	addq	$48, %rsp
	popq	%rbp
	ret
	.seh_endproc
.lcomm currentTime.0,8,8
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders) 13.2.0"
	.def	srand;	.scl	2;	.type	32;	.endef
	.def	puts;	.scl	2;	.type	32;	.endef
	.def	rand;	.scl	2;	.type	32;	.endef
	.def	printf;	.scl	2;	.type	32;	.endef
