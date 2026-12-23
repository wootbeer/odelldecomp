; The routines that copy pictures. The original was assembled with Turbo Assembler, not compiled.
;
;   void far f(void far *src, long srcx, long srcy, void far *dst, long dstx, long dsty,
;              long srcwidth, long dstwidth, long w, long h [, int transparent]);

        .386
SEG5_TEXT segment byte public use16 'CODE'
        assume  cs:SEG5_TEXT

src     equ     [bp+6]
srcx    equ     [bp+0Ah]
srcy    equ     [bp+0Eh]
dst     equ     [bp+12h]
dstx    equ     [bp+16h]
dsty    equ     [bp+1Ah]
srcw    equ     [bp+1Eh]
dstw    equ     [bp+22h]
wid     equ     [bp+26h]
hei     equ     [bp+2Ah]
clear   equ     [bp+2Eh]

enter_  macro
        push    bp
        mov     bp, sp
        push    edi
        push    esi
        push    ds
        push    es
        endm

leave_  macro
        pop     es
        pop     ds
        pop     esi
        pop     edi
        pop     bp
        retf
        endm

        public  _Blit_Copy, _Blit_Draw, _Blit_DrawFlipped, _Blit_DrawDown

; a whole rectangle, bottom row first in the destination
; 5:0fde
_Blit_Copy proc far
        enter_
        xor     esi, esi
        lds     si, dword ptr src
        mov     eax, dword ptr srcy
        imul    eax, dword ptr srcw
        add     esi, eax
        add     esi, dword ptr srcx
        add     esi, 4
        xor     edi, edi
        les     di, dword ptr dst
        mov     eax, dword ptr dsty
        add     eax, dword ptr hei
        dec     eax
        imul    eax, dword ptr dstw
        add     edi, eax
        add     edi, dword ptr dstx
        mov     edx, dword ptr hei
        mov     ecx, dword ptr wid
        sub     dword ptr srcw, ecx
        add     dword ptr dstw, ecx
        mov     ebx, ecx
        shr     ebx, 2
        mov     eax, ecx
        and     eax, 3
a_row:  mov     ecx, ebx
        rep movs dword ptr es:[edi], dword ptr [esi]
        mov     ecx, eax
        rep movs byte ptr es:[edi], byte ptr [esi]
        add     esi, dword ptr srcw
        sub     edi, dword ptr dstw
        dec     edx
        jnz     a_row
        leave_
_Blit_Copy endp

; the same without the pixels of the clear colour
; 5:105c
_Blit_Draw proc far
        enter_
        xor     esi, esi
        lds     si, dword ptr src
        mov     eax, dword ptr srcy
        imul    eax, dword ptr srcw
        add     esi, eax
        xor     edi, edi
        les     di, dword ptr dst
        mov     eax, dword ptr dsty
        add     eax, dword ptr hei
        dec     eax
        imul    eax, dword ptr dstw
        add     edi, eax
        add     edi, dword ptr dstx
        mov     edx, dword ptr hei
        mov     ecx, dword ptr wid
        mov     ax, word ptr clear
        shl     ax, 8
        xor     ebx, ebx
b_row:  push    esi
        push    edi
        mov     ecx, dword ptr wid
        mov     bx, word ptr srcx
        add     bx, cx
        sub     bx, [esi+2]             ; past the last pixel of this row that is not clear?
        jle     b_1
        sub     cx, bx
        jle     b_next
b_1:    mov     bx, word ptr srcx
        cmp     bx, [esi]               ; before the first?
        jae     b_2
        mov     bx, [esi]
        sub     bx, word ptr srcx
        add     edi, ebx
        sub     cx, bx
        jle     b_next
        mov     bx, [esi]
b_2:    add     esi, ebx
        add     esi, 4
b_pix:  mov     al, [esi]
        cmp     al, ah
        je      short b_3
        mov     es:[edi], al
b_3:    inc     esi
        inc     edi
        loop    b_pix
b_next: pop     edi
        pop     esi
        add     esi, dword ptr srcw
        sub     edi, dword ptr dstw
        dec     edx
        jnz     b_row
        leave_
_Blit_Draw endp

; mirrored
; 5:110b
_Blit_DrawFlipped proc far
        enter_
        xor     esi, esi
        lds     si, dword ptr src
        mov     eax, dword ptr srcy
        imul    eax, dword ptr srcw
        add     esi, eax
        xor     edi, edi
        les     di, dword ptr dst
        mov     eax, dword ptr dsty
        add     eax, dword ptr hei
        dec     eax
        imul    eax, dword ptr dstw
        add     edi, eax
        add     edi, dword ptr dstx
        mov     edx, dword ptr hei
        mov     ecx, dword ptr wid
        mov     ax, word ptr clear
        shl     ax, 8
        xor     ebx, ebx
c_row:  push    esi
        push    edi
        mov     ecx, dword ptr wid
        add     edi, ecx
        mov     bx, word ptr srcx
        add     bx, cx
        sub     bx, [esi+2]             ; past the last pixel of this row that is not clear?
        jle     c_1
        sub     cx, bx
        jle     c_next
c_1:    mov     bx, word ptr srcx
        cmp     bx, [esi]               ; before the first?
        jae     c_2
        mov     bx, [esi]
        sub     bx, word ptr srcx
        sub     edi, ebx
        sub     cx, bx
        jle     c_next
        mov     bx, [esi]
c_2:    add     esi, ebx
        add     esi, 4
c_pix:  mov     al, [esi]
        cmp     al, ah
        je      short c_3
        mov     es:[edi], al
c_3:    inc     esi
        dec     edi
        loop    c_pix
c_next: pop     edi
        pop     esi
        add     esi, dword ptr srcw
        sub     edi, dword ptr dstw
        dec     edx
        jnz     c_row
        leave_
_Blit_DrawFlipped endp

; top row first
; 5:11bd
_Blit_DrawDown proc far
        enter_
        xor     esi, esi
        lds     si, dword ptr src
        mov     eax, dword ptr srcy
        imul    eax, dword ptr srcw
        add     esi, eax
        xor     edi, edi
        les     di, dword ptr dst
        mov     eax, dword ptr dsty
        dec     eax
        imul    eax, dword ptr dstw
        add     edi, eax
        add     edi, dword ptr dstx
        mov     edx, dword ptr hei
        mov     ecx, dword ptr wid
        mov     ax, word ptr clear
        shl     ax, 8
        xor     ebx, ebx
d_row:  push    esi
        push    edi
        mov     ecx, dword ptr wid
        mov     bx, word ptr srcx
        add     bx, cx
        sub     bx, [esi+2]             ; past the last pixel of this row that is not clear?
        jle     d_1
        sub     cx, bx
        jle     d_next
d_1:    mov     bx, word ptr srcx
        cmp     bx, [esi]               ; before the first?
        jae     d_2
        mov     bx, [esi]
        sub     bx, word ptr srcx
        add     edi, ebx
        sub     cx, bx
        jle     d_next
        mov     bx, [esi]
d_2:    add     esi, ebx
        add     esi, 4
d_pix:  mov     al, [esi]
        cmp     al, ah
        je      short d_3
        mov     es:[edi], al
d_3:    inc     esi
        inc     edi
        loop    d_pix
d_next: pop     edi
        pop     esi
        add     esi, dword ptr srcw
        add     edi, dword ptr dstw
        dec     edx
        jnz     d_row
        leave_
_Blit_DrawDown endp

SEG5_TEXT ends
        end
