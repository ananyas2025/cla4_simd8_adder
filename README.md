# 4-Bit Carry Look-Ahead Adder and SIMD-Reconfigurable 8-Bit Adder

VLSI design project in TSMC 180 nm technology. A 4-bit carry look-ahead (CLA)
adder is designed at the transistor level. Two 4-bit CLA slices are then joined
through a carry-gating cell to form an 8-bit adder that can run either as one
8-bit adder or as two independent 4-bit adders (SIMD mode). The design goes
through transistor sizing and topology optimisation (ngspice), layout and
extraction (MAGIC), post-layout verification, and an RTL implementation on an
FPGA board (Verilog/Vivado). The full write-up is in `report.pdf`.

## Folder structure

```
.
├── report.pdf                    Final report (IEEE format)
├── report_images/                Figures used in the report
├── mid_eval_presentation.pptx    Mid-evaluation slides
├── spice/                        ngspice netlists and sweep results (.csv)
│   ├── TSMC_180nm.txt            180 nm BSIM3v3.2 model file
│   ├── cla4_cells.inc            Shared gate subcircuits
│   ├── cla4_blocks.inc           Shared block subcircuits
│   ├── inverter/, xor2/          Gate sizing and topology comparisons
│   ├── block_designs/            P/G, carry, sum, D flip-flop and carry-gating blocks
│   ├── integration/              Integrated 4-bit CLA and SIMD 8-bit adder
│   └── postlayout/               Testbenches using MAGIC-extracted netlists
├── magic/                        MAGIC layouts (.mag), extracted netlists (.spice)
│                                 and the SCN6M_DEEP technology file
└── verilog/                      RTL (cla4.v, simd_adder8.v), testbenches, and the
                                  FPGA top module and constraints (boolean_top.v/.xdc)
```
