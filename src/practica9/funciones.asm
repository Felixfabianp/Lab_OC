%macro CICLO 4

.%4_inicio:
	cmp %1, %2
	jge .%4_fin
	%endmacro

	%macro FIN_CICLO 4
	add    %1, %3
	jmp    .%4_inicio

.%4_fin:
	%endmacro

	section .text
	global  minimo
	global  maximo
	global  sumatoria

minimo:
	push ebp
	mov  ebp, esp

	push esi
	push ecx

	mov esi, [ebp + 8]
	xor ecx, ecx
	inc ecx
	mov eax, [esi]

	cmp dword [ebp + 12], 2
	jl  .salida

	CICLO ecx, [ebp + 12], 1, ciclo_min
	cmp eax, [esi + ecx * 4]
	jl  .continuar

	mov eax, [esi + ecx * 4]

.continuar:
	FIN_CICLO ecx, [ebp + 12], 1, ciclo_min

.salida:
	pop ecx
	pop esi
	leave
	ret

maximo:
	push ebp
	mov  ebp, esp

	push esi
	push ecx

	mov esi, [ebp + 8]
	xor ecx, ecx
	inc ecx
	mov eax, [esi]

	cmp dword [ebp + 12], 2
	jl  .salida

	CICLO ecx, [ebp + 12], 1, ciclo_max
	cmp eax, [esi + ecx * 4]
	jge .continuar

	mov eax, [esi + ecx * 4]

.continuar:
	FIN_CICLO ecx, [ebp + 12], 1, ciclo_max

.salida:
	pop ecx
	pop esi
	leave
	ret

sumatoria:
	push ebp
	mov  ebp, esp

	push esi
	push ecx

	mov esi, [ebp + 8]
	xor ecx, ecx
	inc ecx
	mov eax, [esi]

	cmp dword [ebp + 12], 2
	jl  .salida

	CICLO ecx, [ebp + 12], 1, ciclo_suma
	add eax, [esi + ecx * 4]

	FIN_CICLO ecx, [ebp + 12], 1, ciclo_suma

.salida:
	pop ecx
	pop esi
	leave
	ret