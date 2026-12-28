	.include "asm/macros.inc"
	.include "overlay_10_022C2588.inc"

	.text

	arm_func_start ov10_022C2588
ov10_022C2588: ; 0x022C2588
	stmdb sp!, {r3, r4, lr}
	sub sp, sp, #0xc
	mov r4, r0
	cmp r1, #0xaa
	addlt r0, r1, #0xfe
	addlt r0, r0, #0x100
	addge r0, r1, #0xe2
	addge r0, r0, #0x200
	mov r0, r0, lsl #0x10
	mov r3, r2
	mov r1, r0, lsr #0x10
	add r2, sp, #4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r2, [sp]
	mov r0, r4
	mov r1, #0
	bl DecompressAtFromMemoryPointerVeneer
	add r0, sp, #4
	bl UnloadFile
	add sp, sp, #0xc
	ldmia sp!, {r3, r4, pc}
	arm_func_end ov10_022C2588

	arm_func_start ov10_022C25EC
ov10_022C25EC: ; 0x022C25EC
	stmdb sp!, {r3, r4, lr}
	sub sp, sp, #4
	mov r4, r0
	cmp r1, #0xaa
	addlt r0, r1, #0x2a8
	addge r0, r1, #0x31c
	mov r0, r0, lsl #0x10
	mov r3, r2
	mov r1, r0, lsr #0x10
	mov r2, r4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [r4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r0, [sp]
	str r0, [r4, #8]
	add sp, sp, #4
	ldmia sp!, {r3, r4, pc}
	arm_func_end ov10_022C25EC

	arm_func_start ov10_022C2638
ov10_022C2638: ; 0x022C2638
	stmdb sp!, {r4, lr}
	mov r4, r0
	bl UnloadFile
	mov r0, r4
	mov r1, #0xc
	bl MemZero
	ldmia sp!, {r4, pc}
	arm_func_end ov10_022C2638

	arm_func_start ov10_022C2654
ov10_022C2654: ; 0x022C2654
	stmdb sp!, {r3, r4, lr}
	sub sp, sp, #4
	mov r4, r0
	cmp r1, #0xaa
	movlt r0, r1, lsl #0x10
	addge r0, r1, #0x2a8
	movge r0, r0, lsl #0x10
	mov r3, r2
	mov r1, r0, lsr #0x10
	mov r2, r4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [r4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r0, [sp]
	str r0, [r4, #8]
	add sp, sp, #4
	ldmia sp!, {r3, r4, pc}
	arm_func_end ov10_022C2654

	arm_func_start ov10_022C26A0
ov10_022C26A0: ; 0x022C26A0
	stmdb sp!, {r4, lr}
	mov r4, r0
	bl UnloadFile
	mov r0, r4
	mov r1, #0xc
	bl MemZero
	ldmia sp!, {r4, pc}
	arm_func_end ov10_022C26A0

	arm_func_start InitTilesetBuffer
InitTilesetBuffer: ; 0x022C26BC
	stmdb sp!, {r3, r4, lr}
	sub sp, sp, #0xc
	mov r4, r0
	cmp r1, #0xaa
	addlt r0, r1, #0x154
	addge r0, r1, #0xc5
	addge r0, r0, #0x200
	mov r0, r0, lsl #0x10
	mov r3, r2
	mov r1, r0, lsr #0x10
	add r2, sp, #4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r2, [sp]
	ldr r1, _022C271C ; =0x00001C20
	mov r0, r4
	bl DecompressAtNormalVeneer
	add r0, sp, #4
	bl UnloadFile
	add sp, sp, #0xc
	ldmia sp!, {r3, r4, pc}
	.align 2, 0
_022C271C: .word 0x00001C20
	arm_func_end InitTilesetBuffer

	arm_func_start ov10_022C2720
ov10_022C2720: ; 0x022C2720
	stmdb sp!, {r3, r4, r5, r6, lr}
	sub sp, sp, #0xc
	mov r5, r1
	mov r6, r0
	mov r0, r5
	mov r4, r2
	bl IsBackgroundTileset
	cmp r0, #0
	mov r0, r5
	bne _022C2788
	bl ov10_022C27CC
	mov r1, r0
	add r2, sp, #4
	mov r3, r4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r2, [sp]
	mov r0, r6
	mov r1, #0x930
	bl DecompressAtNormalVeneer
	add r0, sp, #4
	bl UnloadFile
	b _022C27C4
_022C2788:
	bl ov10_022C27CC
	mov r1, r0
	add r2, sp, #4
	mov r3, r4
	mov r0, #4
	bl DirectoryFileMngr_OpenDirectoryFile
	ldr r1, [sp, #4]
	add r0, sp, #0
	bl HandleSir0Translation
	ldr r2, [sp]
	mov r0, r6
	mov r1, #0x800
	bl DecompressAtNormalVeneer
	add r0, sp, #4
	bl UnloadFile
_022C27C4:
	add sp, sp, #0xc
	ldmia sp!, {r3, r4, r5, r6, pc}
	arm_func_end ov10_022C2720

	arm_func_start ov10_022C27CC
ov10_022C27CC: ; 0x022C27CC
	cmp r0, #0xaa
	addlt r0, r0, #0xaa
	addge r0, r0, #0xff
	addge r0, r0, #0x200
	mov r0, r0, lsl #0x10
	mov r0, r0, lsr #0x10
	bx lr
	arm_func_end ov10_022C27CC

	arm_func_start ov10_022C27E8
ov10_022C27E8: ; 0x022C27E8
	stmdb sp!, {r3, lr}
	ldr lr, [r2, r3, lsl #2]
	ldr ip, _022C2834 ; =ov10_022DC224
	ldrh lr, [lr]
	str lr, [r0]
	ldr r0, [r2, r3, lsl #2]
	ldrh r0, [r0, #2]
	str r0, [r1]
	ldr r0, [r2, r3, lsl #2]
	add r0, r0, #6
	str r0, [ip, #4]
	ldr r0, [r1]
	cmp r0, #0x3e
	movgt r0, #0x3e
	strgt r0, [r1]
	ldr r0, _022C2834 ; =ov10_022DC224
	mov r1, #0
	strh r1, [r0, #2]
	ldmia sp!, {r3, pc}
	.align 2, 0
_022C2834: .word ov10_022DC224
	arm_func_end ov10_022C27E8

	arm_func_start ov10_022C2838
ov10_022C2838: ; 0x022C2838
	ldr r0, _022C2884 ; =ov10_022DC224
	ldrh r1, [r0, #2]
	cmp r1, #0
	subne r1, r1, #1
	bne _022C2868
	ldr r3, [r0, #4]
	ldrh r2, [r3]
	add r1, r3, #2
	add r1, r1, #2
	strh r2, [r0]
	str r1, [r0, #4]
	ldrh r1, [r3, #2]
_022C2868:
	strh r1, [r0, #2]
	ldrh r1, [r0]
	ldr r0, _022C2888 ; =0x00000FFF
	and r0, r1, r0
	mov r0, r0, lsl #0x10
	mov r0, r0, lsr #0x10
	bx lr
	.align 2, 0
_022C2884: .word ov10_022DC224
_022C2888: .word 0x00000FFF
	arm_func_end ov10_022C2838
