// ==============================================================================
// DISKRON Architecture-Specific Core: Ultra-Fast Storage Zeroing
// Target ABI: AAPCS64 (ARM 64-bit Architecture)
; Instruction Set: ARM NEON (Advanced SIMD)
// ==============================================================================

.global diskron_zero_fill_neon
.align 4

// ------------------------------------------------------------------------------
// void diskron_zero_fill_neon(void* buffer, size_t size_bytes)
// x0 = buffer pointer
// x1 = size in bytes
// ------------------------------------------------------------------------------

diskron_zero_fill_neon:
    cmp     x1, #128
    b.lt    .fallback_scalar

    // Mettre les registres NEON v0-v3 (128-bit chacun) à zéro
    movi    v0.16b, #0
    movi    v1.16b, #0
    movi    v2.16b, #0
    movi    v3.16b, #0

    lsr     x2, x1, #7          // x2 = size / 128 (4 x 32 octets par paire stp)

.loop_128_bytes:
    stp     q0, q1, [x0]
    stp     v2, v3, [x0, #32]
    stp     q0, q1, [x0, #64]
    stp     v2, v3, [x0, #96]

    add     x0, x0, #128
    subs    x2, x2, #1
    b.ne    .loop_128_bytes

    and     x1, x1, #127
    cbz     x1, .done

.fallback_scalar:
    cbz     x1, .done

.loop_bytes:
    strb    wzr, [x0], #1
    subs    x1, x1, #1
    b.ne    .loop_bytes

.done:
    ret