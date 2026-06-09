# Top-level Makefile for rv32i-core
# Phase 3 setup: Verilator hello-world build

# Default target: build and run the counter testbench
.PHONY: counter
counter:
	verilator --cc --exe --build --trace \
	    --top-module counter \
	    -Mdir sim/obj_counter \
	    -CFLAGS "-I$(CURDIR)/tb" \
	    $(CURDIR)/rtl/counter.sv \
	    $(CURDIR)/tb/counter_tb.cpp
	./sim/obj_counter/Vcounter

# Clean simulation artifacts
.PHONY: clean
clean:
	rm -rf sim/obj_* sim/*.vcd

# Open the most recent VCD in GTKWave
.PHONY: wave
wave:
	gtkwave sim/counter.vcd &
