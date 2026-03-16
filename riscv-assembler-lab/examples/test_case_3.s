start:
    addi x1, x0, 1
    addi x2, x0, 2
    addi x3, x0, 3
    addi x4, x0, 4
    addi x5, x0, 5
    addi x6, x0, 6
    addi x7, x0, 7
    addi x8, x0, 8
    addi x9, x0, 9
    addi x10, x0, 10
    # Add block
    add x11, x1, x2
    add x12, x2, x3
    add x13, x3, x4
    add x14, x4, x5
    add x15, x5, x6
    add x16, x6, x7
    add x17, x7, x8
    add x18, x8, x9
    add x19, x9, x10
    add x20, x10, x11
    # Sub block
    sub x21, x20, x19
    sub x22, x19, x18
    sub x23, x18, x17
    sub x24, x17, x16
    sub x25, x16, x15
    sub x26, x15, x14
    sub x27, x14, x13
    sub x28, x13, x12
    sub x29, x12, x11
    sub x30, x11, x10
    sub x31, x10, x9
    # And block
    and x1, x2, x3
    and x2, x3, x4
    and x3, x4, x5
    and x4, x5, x6
    and x5, x6, x7
    and x6, x7, x8
    and x7, x8, x9
    and x8, x9, x10
    and x9, x10, x11
    and x10, x11, x12
    # Or block
    or x11, x12, x13
    or x12, x13, x14
    or x13, x14, x15
    or x14, x15, x16
    or x15, x16, x17
    or x16, x17, x18
    or x17, x18, x19
    or x18, x19, x20
    or x19, x20, x21
    or x20, x21, x22
    # Xor block
    xor x21, x22, x23
    xor x22, x23, x24
    xor x23, x24, x25
    xor x24, x25, x26
    xor x25, x26, x27
    xor x26, x27, x28
    xor x27, x28, x29
    xor x28, x29, x30
    xor x29, x30, x31
    xor x30, x31, x1
    # Shifts block
    sll x1, x2, x3
    srl x2, x3, x4
    sra x3, x4, x5
    sll x4, x5, x6
    srl x5, x6, x7
    sra x6, x7, x8
    sll x7, x8, x9
    srl x8, x9, x10
    sra x9, x10, x11
    # Immediate block
    andi x10, x11, 15
    ori x11, x12, 16
    xori x12, x13, 17
    slli x13, x14, 2
    srli x14, x15, 2
    srai x15, x16, 2
    slti x16, x17, 10
    sltiu x17, x18, 10
    # memory block
    sw x1, 0(x0)
    sw x2, 4(x0)
    sw x3, 8(x0)
    sw x4, 12(x0)
    sw x5, 16(x0)
    lw x6, 0(x0)
    lw x7, 4(x0)
    lw x8, 8(x0)
    lw x9, 12(x0)
    lw x10, 16(x0)
    sb x11, 20(x0)
    sh x12, 24(x0)
    lb x13, 20(x0)
    lbu x14, 20(x0)
    lh x15, 24(x0)
    lhu x16, 24(x0)
    # Control block
    beq x1, x2, skip
    bne x2, x3, skip
    blt x3, x4, skip
    bge x4, x5, skip
    bltu x5, x6, skip
    bgeu x6, x7, skip
skip:
    jal x31, loop_start
loop_start:
    jalr x0, 0(x31)
