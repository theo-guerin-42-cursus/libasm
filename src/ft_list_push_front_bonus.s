%define NULL 0
%define STRUCT_SIZE 16
%define STRUCT_DATA_OFFSET 0
%define STRUCT_NEXT_OFFSET 8

global ft_list_push_front
extern malloc

section .text
ft_list_push_front:
	push rbp
	mov rbp, rsp

; malloc
	push rdi
	push rsi
	mov rdi, STRUCT_SIZE
	call malloc
	pop rsi
	pop rdi
	cmp rax, NULL
	je .end

; push
	mov QWORD [rax + STRUCT_DATA_OFFSET], rsi
	mov rdx, QWORD [rdi]
	mov QWORD [rax + STRUCT_NEXT_OFFSET], rdx
	mov QWORD [rdi], rax

.end:
	mov rsp, rbp
	pop rbp
	ret
