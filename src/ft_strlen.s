global ft_strlen

section .text
ft_strlen:
	mov rax, rdi
	dec rax

.loop:
	inc rax
	cmp BYTE [rax], 0
	jne .loop

; end
	sub rax, rdi
	ret
