start:
    addi x1, x0, 10
    addi x2, x0, 20
    add x3, x1, x2
    sub x4, x2, x1
    and x5, x1, x2
    or x6, x1, x2
    xor x7, x1, x2
    slli x8, x1, 2
    srli x9, x2, 1
    srai x10, x2, 1
    slt x11, x1, x2
    sltu x12, x1, x2
    sw x3, 0(x0)
    lw x13, 0(x0)
    beq x1, x2, skip
    bne x1, x2, forward
skip:
    jal x0, end
forward:
    jal x1, start
end:
