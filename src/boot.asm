[bits 16]
[org 0x7c00]

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    mov [BOOT_DRIVE], dl

    ; Kernel ko memory address 0x10000 par load karo (15 sectors = 7.5KB)
    mov bx, 0x1000
    mov es, bx
    xor bx, bx
    mov dh, 15
    mov dl, [BOOT_DRIVE]
    call disk_load

    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEG:protected_mode_entry

disk_load:
    pusha
    mov ah, 0x02
    mov al, dh
    mov ch, 0x00
    mov dh, 0x00
    mov cl, 0x02
    int 0x13
    jc disk_error
    popa
    ret

disk_error:
    mov bl, ah          ; save BIOS error code before it gets clobbered
    mov ah, 0x0e
    mov al, 'E'
    int 0x10

    ; print error code as 2 hex digits
    mov al, bl
    shr al, 4
    call print_hex_digit
    mov al, bl
    and al, 0x0f
    call print_hex_digit
    jmp $

print_hex_digit:
    cmp al, 10
    jl .digit
    add al, 'A' - 10 - '0'
.digit:
    add al, '0'
    mov ah, 0x0e
    int 0x10
    ret

BOOT_DRIVE db 0

gdt_start:
    dq 0x0
gdt_code:
    dw 0xffff, 0x0
    db 0x0, 10011010b, 11001111b, 0x0
gdt_data:
    dw 0xffff, 0x0
    db 0x0, 10010010b, 11001111b, 0x0
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

[bits 32]
protected_mode_entry:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000

    jmp CODE_SEG:0x10000

times 510-($-$$) db 0
dw 0xaa55
