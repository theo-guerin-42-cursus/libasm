global ft_atoi_base

section .text
ft_atoi_base:
	push rbp
	mov rbp, rsp
	sub rsp, 256

; initialize_memory
	mov rcx, 0
.initialize_memory_loop:
	cmp ecx, 256
	je .initialize_memory_end
	mov BYTE [rbp - 256 + rcx], 255
	inc ecx
	jmp .initialize_memory_loop
.initialize_memory_end:

; populate_lookup_table
	mov rdx, 0
	mov r8, 0
.populate_lookup_table_loop:
	mov dl, BYTE [rsi + r8]
	cmp dl, 0
	je .populate_lookup_table_end
	cmp BYTE [rbp - 256 + rdx], 255
	jne .handle_error
	cmp dl, '+'
	je .handle_error
	cmp dl, '-'
	je .handle_error
	cmp dl, ' '
	je .handle_error
	cmp dl, 9 ; '\t'
	je .handle_error
	cmp dl, 10 ; '\n'
	je .handle_error
	cmp dl, 11 ; '\v'
	je .handle_error
	cmp dl, 12 ; '\f'
	je .handle_error
	cmp dl, 13 ; '\r'
	je .handle_error
	mov BYTE [rbp - 256 + rdx], r8b
	inc r8b
	jmp .populate_lookup_table_loop
.populate_lookup_table_end:

.skip_whitespace:
	mov dl, BYTE [rdi]
	cmp dl, ' '
	je .skip_whitespace_inc
	cmp dl, 9 ; '\t'
	je .skip_whitespace_inc
	cmp dl, 10 ; '\n'
	je .skip_whitespace_inc
	cmp dl, 11 ; '\v'
	je .skip_whitespace_inc
	cmp dl, 12 ; '\f'
	je .skip_whitespace_inc
	cmp dl, 13 ; '\r'
	je .skip_whitespace_inc
	jmp .skip_whitespace_end
.skip_whitespace_inc:
	inc rdi
	jmp .skip_whitespace
.skip_whitespace_end:

; parse_sign
	mov r9d, 1
.parse_sign_loop:
	mov dl, BYTE [rdi]
	cmp dl, '-'
	je .invert_sign
	cmp dl, '+'
	je .continue_sign_parsing
	jmp .parse_sign_end
.invert_sign:
	neg r9d
.continue_sign_parsing:
	inc rdi
	jmp .parse_sign_loop
.parse_sign_end:

; parse_number
	mov rcx, 0
	mov eax, 0
.parse_number_loop:
	mov cl, BYTE [rdi]
	mov cl, BYTE [rbp - 256 + rcx]
	cmp cl, 255
	je .parse_number_end
	mul r8d
	add eax, ecx
	inc rdi
	jmp .parse_number_loop
.parse_number_end:
	imul eax, r9d
	jmp .end

.handle_error:
	mov eax, 0

.end:
	mov rsp, rbp
	pop rbp
	ret
