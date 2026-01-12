%define NULL 0

global ft_strdup
extern ft_strlen
extern ft_strcpy
extern malloc

section .text
ft_strdup:
	push rbp
	mov rbp, rsp

; strlen
	push rdi
	call ft_strlen

; malloc
	mov rdi, rax
	inc rdi
	call malloc
	pop rsi
	cmp rax, NULL
	je .end

; strcpy
	mov rdi, rax
	call ft_strcpy

.end:
	mov rsp, rbp
	pop rbp
	ret
