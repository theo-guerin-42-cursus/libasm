%define SYS_WRITE 1

global ft_write
extern __errno_location

section .text
ft_write:
	push rbp
	mov rbp, rsp

; read
	mov rax, SYS_WRITE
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
