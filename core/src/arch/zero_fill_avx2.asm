; ==============================================================================
; DISKRON Architecture-Specific Core: Ultra-Fast Memory & Storage Zeroing
; Target ABI: x86_64 System V / Windows x64
; Instruction Set: AVX2 + Non-Temporal Stream Stores
; ==============================================================================

global diskron_zero_fill_avx2

section .text

; ------------------------------------------------------------------------------
; void diskron_zero_fill_avx2(void* buffer, size_t size_bytes)
;
; Registers (System V ABI - Linux/macOS):
;   rdi = buffer address (must be 32-byte aligned for optimal performance)
;   rsi = size in bytes (must be a multiple of 256 bytes)
;
; Registers (Windows x64 ABI):
;   rcx = buffer address
;   rdx = size in bytes
; ------------------------------------------------------------------------------

diskron_zero_fill_avx2:
#if defined(_WIN32) || defined(_WIN64)
    mov     rdi, rcx            ; Aligner avec l'ABI Windows
    mov     rsi, rdx
#endif

    ; S'assurer que la taille est supérieure ou égale à 256 octets
    cmp     rsi, 256
    jb      .fallback_scalar

    ; Remettre le registre AVX YMM0 à zéro
    vpxor   ymm0, ymm0, ymm0

    ; Calculer le nombre de blocs de 256 octets (8 x 32 octets par itération)
    mov     rax, rsi
    shr     rax, 8              ; rax = rsi / 256

.loop_256_bytes:
    ; Écritures non-temporales (bypasse les caches L1/L2/L3 pour maximiser le débit vers le bus d'E/S)
    vmovntdq [rdi + 0*32], ymm0
    vmovntdq [rdi + 1*32], ymm0
    vmovntdq [rdi + 2*32], ymm0
    vmovntdq [rdi + 3*32], ymm0
    vmovntdq [rdi + 4*32], ymm0
    vmovntdq [rdi + 5*32], ymm0
    vmovntdq [rdi + 6*32], ymm0
    vmovntdq [rdi + 7*32], ymm0

    add     rdi, 256
    dec     rax
    jnz     .loop_256_bytes

    ; Traitement du reste (< 256 octets)
    and     rsi, 255
    jz      .done

.fallback_scalar:
    ; Traitement scalaire standard pour les octets alignés restants
    test    rsi, rsi
    jz      .done

.loop_bytes:
    mov     byte [rdi], 0
    inc     rdi
    dec     rsi
    jnz     .loop_bytes

.done:
    sfence                      ; Garantit la visibilité globale des magasins non-temporaux
    vzeroupper                  ; Nettoie l'état supérieur des registres AVX pour éviter le penalty SSE
    ret