; ==============================================================================
; DISKRON Architecture-Specific Core: Ultra-Fast Storage Zeroing
; Target ABI: x86_64 System V / Windows x64
; Instruction Set: AVX-512 Foundation (ZMM Non-Temporal Stream Stores)
; ==============================================================================

global diskron_zero_fill_avx512

section .text

; ------------------------------------------------------------------------------
; void diskron_zero_fill_avx512(void* buffer, size_t size_bytes)
; ------------------------------------------------------------------------------

diskron_zero_fill_avx512:
#if defined(_WIN32) || defined(_WIN64)
    mov     rdi, rcx            ; Aligner l'ABI Windows sur System V
    mov     rsi, rdx
#endif

    cmp     rsi, 512
    jb      .fallback_scalar

    ; Remettre à zéro le registre ZMM0 sur 512 bits
    vpxord  zmm0, zmm0, zmm0

    mov     rax, rsi
    shr     rax, 9              ; rax = rsi / 512 (8 x 64 octets par itération)

.loop_512_bytes:
    vmovntdq [rdi + 0*64], zmm0
    vmovntdq [rdi + 1*64], zmm0
    vmovntdq [rdi + 2*64], zmm0
    vmovntdq [rdi + 3*64], zmm0
    vmovntdq [rdi + 4*64], zmm0
    vmovntdq [rdi + 5*64], zmm0
    vmovntdq [rdi + 6*64], zmm0
    vmovntdq [rdi + 7*64], zmm0

    add     rdi, 512
    dec     rax
    jnz     .loop_512_bytes

    and     rsi, 511
    jz      .done

.fallback_scalar:
    test    rsi, rsi
    jz      .done

.loop_bytes:
    mov     byte [rdi], 0
    inc     rdi
    dec     rsi
    jnz     .loop_bytes

.done:
    sfence
    vzeroupper
    ret