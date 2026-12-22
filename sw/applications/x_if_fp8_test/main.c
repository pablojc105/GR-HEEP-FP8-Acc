#include <stdio.h>
#include <stdint.h>
/**
* @brief Performs bit-reversal on a 32-bit integer using a custom RISC-V instruction.
*
* This function utilizes an inline assembly instruction to execute a custom RISC-V
* operation (BITREV), which reverses the order of bits in the input value.
*
* @param val The 32-bit integer whose bits will be reversed.
* @return uint32_t The bit-reversed result.
*
* The `.insn` directive is used to encode a custom RISC-V instruction with the following format:
*
* .insn r opcode, funct3, funct7, rd, rs1, rs2
*
*- `r` specifies that this is an R-type (register-based) instruction.
*- `0x2B` (0101011) is on of the opcodes for custom RISC-V extensions.
*- `0x7` is the `funct3` field, which helps define the operation.
*- `0x02` (00000_10) is the `funct7` field, which further specifies the BITREV operation.
*- `%0` (rd) is the destination register where the output (result) is stored.
*- `%1` (rs1) is the source register containing the input value (val).
*- `zero` (rs2) is a hardcoded register operand set to zero, as this instruction only requires one input register.
*/

static inline uint32_t xfp8e4m3(uint32_t a, uint32_t b) {
uint32_t result;
asm volatile (
    ".insn r 0x2B, 0x7, 0x03, %0, %1, %2" // Custom encoding for FP8E4M3
    : "=r"(result) // Output operand (rd)
    : "r"(a), "r"(b) // Input operands (rs1, rs2)
    );
    return result;
}

static inline uint32_t xfp8e5m2(uint32_t a, uint32_t b) {
uint32_t result;
asm volatile (
    ".insn r 0x2B, 0x7, 0x01, %0, %1, %2" // Custom encoding for FP8E5M2
    : "=r"(result) // Output operand (rd)
    : "r"(a), "r"(b) // Input operands (rs1, rs2)
    );
    return result;
}

int main() {
    volatile uint32_t x[8] = {0x3C, 0x3C, 0xBC,0x3C, 0x01, 0x7B, 0x7C, 0x7D};
    volatile uint32_t y[8] = {0x3E, 0xBC, 0xBC, 0x01, 0x01, 0x7B, 0x3C, 0x3C};
    volatile uint32_t result;
    printf("FP8E5M2 TEST\n");
    for (int i = 0; i < 8; i++) {
        result = xfp8e5m2(x[i], y[i]);
    printf("OPA 0x%08X || OPB 0x%08X  RESULT: 0x%08X\n", x[i], y[i], result);
    }
    
    x[0] = 0x3C;
    x[1] = 0x3C;
    x[2] = 0xBC;
    x[3] = 0x73;
    x[4] = 0x02;
    x[5] = 0x7B;
    x[6] = 0x7F;
    x[7] = 0x00;
    
    y[0] = 0x3C;
    y[1] = 0xBC;
    y[2] = 0xBC;
    y[3] = 0x73;
    y[4] = 0x01;
    y[5] = 0x40;
    y[6] = 0x3C;
    y[7] = 0x00;

    printf("FP8E4M3 TEST\n");
    for (int i = 0; i < 8; i++) {
        result = xfp8e4m3(x[i], y[i]);
    printf("OPA 0x%08X || OPB 0x%08X  RESULT: 0x%08X\n", x[i], y[i], result);
    }

    return 0;
}