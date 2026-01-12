global ft_strcmp

section .text
ft_strcmp:

.loop:
	mov al, BYTE [rdi]
	cmp al, BYTE [rsi]
	jne .not_equal
	inc rdi
	inc rsi
	cmp al, 0
	jne .loop

; end of string
	mov eax, 0
	jmp .end

.not_equal:
	sub al, BYTE [rsi]
	movsx eax, al

.end:
	ret
