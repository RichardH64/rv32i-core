# Top-level Makefile for rv32i-core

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

.PHONY: regfile
regfile:
	verilator --cc --exe --build --trace \
	    --top-module regfile \
	    -Mdir sim/obj_regfile \
	    -CFLAGS "-I$(CURDIR)/tb" \
	    $(CURDIR)/rtl/regfile.sv \
	    $(CURDIR)/tb/regfile_tb.cpp
	./sim/obj_regfile/Vregfile

.PHONY: alu
alu:
	verilator --cc --exe --build --trace \
	    --top-module alu \
	    -Mdir sim/obj_alu \
	    -CFLAGS "-I$(CURDIR)/tb" \
	    $(CURDIR)/rtl/alu.sv \
	    $(CURDIR)/tb/alu_tb.cpp
	./sim/obj_alu/Valu

# Clean simulation artifacts
.PHONY: clean
clean:
	rm -rf sim/obj_* sim/*.vcd

# Open the most recent VCD in GTKWave
.PHONY: wave
wave:
	gtkwave sim/regfile.vcd &
