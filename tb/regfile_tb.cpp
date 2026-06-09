#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vregfile.h"

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    Verilated::traceEverOn(true);

    Vregfile* dut = new Vregfile;
    VerilatedVcdC* tfp = new VerilatedVcdC;
    dut->trace(tfp, 99);
    tfp->open("sim/regfile.vcd");

    vluint64_t sim_time = 0;
    auto tick = [&]() {
        dut->clk = 0; dut->eval();
        tfp->dump(sim_time++);
        dut->clk = 1; dut->eval();
        tfp->dump(sim_time++);
    };

    // Init
    dut->clk = 0; dut->wrt_en = 0;
    dut->rs1_addr = 0; dut->rs2_addr = 0;
    dut->rd_addr = 0; dut->rd_data = 0;
    tick();

    // Write 0xDEADBEEF to x1
    dut->wrt_en = 1; dut->rd_addr = 1; dut->rd_data = 0xDEADBEEF;
    tick();

    // Read back x1
    dut->wrt_en = 0; dut->rs1_addr = 1;
    tick();
    assert(dut->rs1_data == 0xDEADBEEF && "x1 read failed");

    // x0 hardwired zero
    dut->wrt_en = 1; dut->rd_addr = 0; dut->rd_data = 0xFFFFFFFF;
    tick();
    dut->wrt_en = 0; dut->rs1_addr = 0;
    tick();
    assert(dut->rs1_data == 0x0 && "x0 not zero");

    printf("All tests passed\n");

    tfp->close();
    delete dut;
    return 0;
}