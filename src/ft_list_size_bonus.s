%define NULL 0
%define STRUCT_NEXT_OFFSET 8

global ft_list_size

section .text
ft_list_size:
	mov eax, 0

.loop:
	cmp rdi, 0
	je .end
	inc eax
	mov rdi, QWORD [rdi + STRUCT_NEXT_OFFSET]
	jmp .loop

.end:
	ret
