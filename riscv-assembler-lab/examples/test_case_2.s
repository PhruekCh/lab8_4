_start:
    addi x1, x0, 100
    addi x2, x0, 0
    addi x3, x0, 0
    addi x4, x0, 4

loop:
    bge x2, x1, done
    add x3, x3, x2
    add x2, x2, x4
    
    addi x5, x2, 1
    slli x6, x5, 2
    srli x7, x6, 1
    srai x8, x7, 1
    and x9, x8, x5
    or x10, x9, x5
    xor x11, x10, x5

    slt x12, x5, x2
    slti x13, x5, 10
    sltiu x14, x5, 10
    sltu x15, x5, x2

    sw x3, 4(x0)
    lw x16, 4(x0)
    sh x3, 8(x0)
    lh x17, 8(x0)
    sb x3, 12(x0)
    lb x18, 12(x0)
    lbu x19, 12(x0)
    lhu x20, 8(x0)

    blt x2, x1, loop_cont
loop_cont:
    bgeu x2, x0, loop_cont2
loop_cont2:
    bltu x2, x1, loop_cont3
loop_cont3:
    beq x0, x0, jump_over
    jal x0, loop
jump_over:
    jal x0, loop

done:
    jalr x0, 0(x1)
    add x1, x1, x1
    add x2, x2, x2
    add x3, x3, x3
    sub x1, x1, x2
    sub x2, x2, x3
    sub x3, x3, x1
