// Testbench driver for the counter module.
// Toggles the clock, asserts reset briefly, then lets the counter run.

#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vcounter.h"

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);

    // Instantiate the DUT (Device Under Test)
    Vcounter* dut = new Vcounter;

    // Set up VCD waveform dumping
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 99);
    trace->open("sim/counter.vcd");

    // Simulation time (in ps, our convention)
    vluint64_t sim_time = 0;

    // Assert reset for the first 4 ticks
    dut->reset = 1;
    dut->clk = 0;

    while (sim_time < 200) {
        dut->clk = !dut->clk;          // toggle clock
        if (sim_time > 8) dut->reset = 0;  // release reset after a bit
        dut->eval();                    // recompute outputs
        trace->dump(sim_time);          // record waveform
        sim_time += 5;                  // 5 ps per half-period -> 10 ps period
    }

    trace->close();
    delete dut;
    delete trace;
    return 0;
}
