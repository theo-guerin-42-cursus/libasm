%define SYS_READ 0

global ft_read
extern __errno_location

section .text
ft_read:
	push rbp
	mov rbp, rsp

; read
	mov rax, SYS_READ
	syscall
	cmp rax, 0
	jge .end

; error
	mov rbx, rax
	neg rbx
	call __errno_location
	mov QWORD [rax], rbx
	mov rax, -1

.end:
	mov rsp, rbp
	pop rbp
	ret
