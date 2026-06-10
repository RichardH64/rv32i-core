#include <verilated.h>
#include <verilated_vcd_c.h>
#include <cstdio>
#include <cstdint>
#include "Valu.h"

#define ALU_ADD  0b0000
#define ALU_SUB  0b1000
#define ALU_XOR  0b0100
#define ALU_OR   0b0110
#define ALU_AND  0b0111
#define ALU_SLL  0b0001
#define ALU_SRL  0b0101
#define ALU_SRA  0b1101
#define ALU_SLT  0b0010
#define ALU_SLTU 0b0011

struct test_case {
    uint32_t a;
    uint32_t b;
    uint8_t  op;
    uint32_t expected_result;
    uint8_t  expected_zero;
    const char* name;
};

// Helper to run one test
bool run_test(Valu* dut, const test_case& tc) {
    dut->rs1 = tc.a;
    dut->rs2 = tc.b;
    dut->alu_op = tc.op;
    dut->eval();
    
    bool result_ok = (dut->rd == tc.expected_result);
    bool zero_ok = (dut->zero == tc.expected_zero);
    
    if (result_ok && zero_ok) {
        printf("PASS: %s\n", tc.name);
        return true;
    } else {
        printf("FAIL: %s\n", tc.name);
        printf("  a=0x%08x b=0x%08x op=%d\n", tc.a, tc.b, tc.op);
        printf("  expected: rd=0x%08x zero=%d\n", tc.expected_result, tc.expected_zero);
        printf("  got:      rd=0x%08x zero=%d\n", dut->rd, dut->zero);
        return false;
    }
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Valu* dut = new Valu;
    
    test_case tests[] = {
        // ADD
        {1, 1, ALU_ADD, 2, 0, "ADD 1+1=2"},
        {0, 0, ALU_ADD, 0, 1, "ADD 0+0=0 (zero flag)"},
        {0x7FFFFFFF, 1, ALU_ADD, 0x80000000, 0, "ADD max_pos+1 wraps to max_neg"},
        {0xFFFFFFFF, 1, ALU_ADD, 0, 1, "ADD -1+1=0 (zero flag)"},
        {42, 58, ALU_ADD, 100, 0, "ADD 42+58=100"},

        // SUB
        {5, 3, ALU_SUB, 2, 0, "SUB 5-3=2"},
        {5, 5, ALU_SUB, 0, 1, "SUB 5-5=0 (BEQ case)"},
        {3, 5, ALU_SUB, 0xFFFFFFFE, 0, "SUB 3-5=-2"},
        {0, 1, ALU_SUB, 0xFFFFFFFF, 0, "SUB 0-1=-1"},

        // AND
        {0xFF00FF00, 0x0F0F0F0F, ALU_AND, 0x0F000F00, 0, "AND bit pattern"},
        {0xDEADBEEF, 0, ALU_AND, 0, 1, "AND with 0 = 0"},
        {0xFFFFFFFF, 0xFFFFFFFF, ALU_AND, 0xFFFFFFFF, 0, "AND all ones"},

        // OR
        {0xFF00FF00, 0x0F0F0F0F, ALU_OR, 0xFF0FFF0F, 0, "OR bit pattern"},
        {0, 0, ALU_OR, 0, 1, "OR 0|0=0"},
        {0x12345678, 0, ALU_OR, 0x12345678, 0, "OR with 0 = identity"},

        // XOR
        {0xAAAAAAAA, 0xAAAAAAAA, ALU_XOR, 0, 1, "XOR with self = 0"},
        {0xAAAAAAAA, 0x55555555, ALU_XOR, 0xFFFFFFFF, 0, "XOR alternating bits"},
        {0xDEADBEEF, 0xFFFFFFFF, ALU_XOR, 0x21524110, 0, "XOR with all ones = invert"},

        // SLL
        {1, 4, ALU_SLL, 16, 0, "SLL 1<<4=16"},
        {1, 31, ALU_SLL, 0x80000000, 0, "SLL 1<<31"},
        {1, 32, ALU_SLL, 1, 0, "SLL 1<<32 wraps to <<0"},
        {0xFFFFFFFF, 1, ALU_SLL, 0xFFFFFFFE, 0, "SLL all ones <<1"},
        {0xFFFFFFFF, 31, ALU_SLL, 0x80000000, 0, "SLL all ones <<31"},

        // SRL
        {0x80000000, 1, ALU_SRL, 0x40000000, 0, "SRL 0x80000000>>1 (zero-fill)"},
        {0xFFFFFFFF, 31, ALU_SRL, 1, 0, "SRL all ones >>31 = 1"},
        {1, 1, ALU_SRL, 0, 1, "SRL 1>>1=0 (zero flag)"},
        {0xDEADBEEF, 4, ALU_SRL, 0x0DEADBEE, 0, "SRL nibble shift"},

        // SRA
        {0x80000000, 1, ALU_SRA, 0xC0000000, 0, "SRA 0x80000000>>1 (sign-extend)"},
        {0xFFFFFFFF, 1, ALU_SRA, 0xFFFFFFFF, 0, "SRA -1>>1 stays -1"},
        {0xFFFFFFFF, 31, ALU_SRA, 0xFFFFFFFF, 0, "SRA -1>>31 stays -1"},
        {0x40000000, 1, ALU_SRA, 0x20000000, 0, "SRA positive shifts like SRL"},
        {0x80000000, 31, ALU_SRA, 0xFFFFFFFF, 0, "SRA full shift of min_neg"},

        // SLT
        {1, 2, ALU_SLT, 1, 0, "SLT 1<2 true"},
        {2, 1, ALU_SLT, 0, 1, "SLT 2<1 false (zero flag)"},
        {5, 5, ALU_SLT, 0, 1, "SLT 5<5 false"},
        {0xFFFFFFFF, 0, ALU_SLT, 1, 0, "SLT -1<0 true (signed)"},
        {0, 0xFFFFFFFF, ALU_SLT, 0, 1, "SLT 0<-1 false (signed)"},
        {0x80000000, 0x7FFFFFFF, ALU_SLT, 1, 0, "SLT min_neg < max_pos"},

        // SLTU
        {1, 2, ALU_SLTU, 1, 0, "SLTU 1<2 true"},
        {2, 1, ALU_SLTU, 0, 1, "SLTU 2<1 false"},
        {0xFFFFFFFF, 0, ALU_SLTU, 0, 1, "SLTU huge<0 false (unsigned)"},
        {0, 0xFFFFFFFF, ALU_SLTU, 1, 0, "SLTU 0<huge true (unsigned)"},
        {0x80000000, 0x7FFFFFFF, ALU_SLTU, 0, 1, "SLTU min_neg(as unsigned) > max_pos"},
    };
    
    int pass = 0, fail = 0;
    for (const auto& tc : tests) {
        if (run_test(dut, tc)) pass++;
        else fail++;
    }
    
    printf("\n%d passed, %d failed\n", pass, fail);
    delete dut;
    return (fail == 0) ? 0 : 1;
}