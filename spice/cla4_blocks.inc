* Block-Level Subcircuits - 4-bit CLA and SIMD-Reconfigurable 8-bit Adder

* P/G Block - optimised widths (from pg_optimised.cir)
.subckt PG4 A0 A1 A2 A3 B0 B1 B2 B3 P0 P1 P2 P3 G0 G1 G2 G3 vdd WXP=0.45u WXN=0.27u WGP=3.06u WGN=1.80u WIP=1.80u WIN=0.90u
    * Propagate - transmission-gate XOR2
    XP0 A0 B0 P0 vdd XOR2 Wn={WXN} Wp={WXP}
    XP1 A1 B1 P1 vdd XOR2 Wn={WXN} Wp={WXP}
    XP2 A2 B2 P2 vdd XOR2 Wn={WXN} Wp={WXP}
    XP3 A3 B3 P3 vdd XOR2 Wn={WXN} Wp={WXP}

    * Generate - NAND2 + inverter AND2
    XA0 A0 B0 G0 vdd AND2 Wn={WGN} Wp={WGP} Wni={WIN} Wpi={WIP}
    XA1 A1 B1 G1 vdd AND2 Wn={WGN} Wp={WGP} Wni={WIN} Wpi={WIP}
    XA2 A2 B2 G2 vdd AND2 Wn={WGN} Wp={WGP} Wni={WIN} Wpi={WIP}
    XA3 A3 B3 G3 vdd AND2 Wn={WGN} Wp={WGP} Wni={WIN} Wpi={WIP}
.ends PG4

* Carry Block - multi-stage NAND2 implementation (from carry_optimised.cir)
.subckt CARRY4 P0 P1 P2 P3 G0 G1 G2 G3 C0 C1 C2 C3 C4 vdd WCN=0.90u WCP=1.80u
    * C1 = G0 + P0*C0
    XAND_C1 P0 C0 T10 vdd AND2
    XOR_C1 G0 T10 C1 vdd OR2 Wn={WCN} Wp={WCP}

    * C2 = G1 + P1*G0 + P1*P0*C0
    XAND_C2_1 P1 G0 T20 vdd AND2
    XAND_C2_2 P1 P0 T21 vdd AND2
    XAND_C2_3 T21 C0 T22 vdd AND2

    XOR_C2_1 G1 T20 U20 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C2_2 U20 T22 C2 vdd OR2 Wn={WCN} Wp={WCP}

    * C3 = G2 + P2*G1 + P2*P1*G0 + P2*P1*P0*C0
    XAND_C3_1 P2 G1 T30 vdd AND2
    XAND_C3_2 P2 P1 T31 vdd AND2
    XAND_C3_3 T31 G0 T32 vdd AND2
    XAND_C3_4 T31 P0 T33 vdd AND2
    XAND_C3_5 T33 C0 T34 vdd AND2

    XOR_C3_1 G2 T30 U30 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C3_2 U30 T32 U31 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C3_3 U31 T34 C3 vdd OR2 Wn={WCN} Wp={WCP}

    * C4 = G3 + P3*G2 + P3*P2*G1 + P3*P2*P1*G0 + P3*P2*P1*P0*C0
    XAND_C4_1 P3 G2 T40 vdd AND2
    XAND_C4_2 P3 P2 T41 vdd AND2
    XAND_C4_3 T41 G1 T42 vdd AND2
    XAND_C4_4 T41 P1 T43 vdd AND2
    XAND_C4_5 T43 G0 T44 vdd AND2
    XAND_C4_6 T43 P0 T45 vdd AND2
    XAND_C4_7 T45 C0 T46 vdd AND2

    XOR_C4_1 G3 T40 U40 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C4_2 U40 T42 U41 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C4_3 U41 T44 U42 vdd OR2 Wn={WCN} Wp={WCP}
    XOR_C4_4 U42 T46 C4 vdd OR2 Wn={WCN} Wp={WCP}
.ends CARRY4

* Sum Block - optimised XOR2 cells (from sum_optimised.cir)
.subckt SUM4 P0 P1 P2 P3 C0 C1 C2 C3 S0 S1 S2 S3 vdd Wn=0.36u Wp=0.36u
    X0 P0 C0 S0 vdd XOR2 Wn={Wn} Wp={Wp}
    X1 P1 C1 S1 vdd XOR2 Wn={Wn} Wp={Wp}
    X2 P2 C2 S2 vdd XOR2 Wn={Wn} Wp={Wp}
    X3 P3 C3 S3 vdd XOR2 Wn={Wn} Wp={Wp}
.ends SUM4

* 4-bit CLA Adder - P/G Block + Carry Block + Sum Block
.subckt CLA4 A0 A1 A2 A3 B0 B1 B2 B3 C0 S0 S1 S2 S3 C4 vdd
    XPG A0 A1 A2 A3 B0 B1 B2 B3 P0 P1 P2 P3 G0 G1 G2 G3 vdd PG4
    XCARRY P0 P1 P2 P3 G0 G1 G2 G3 C0 C1 C2 C3 C4 vdd CARRY4
    XSUM P0 P1 P2 P3 C0 C1 C2 C3 S0 S1 S2 S3 vdd SUM4
.ends CLA4

* TSPC D Flip-Flop - positive-edge-triggered (from tspc_dff.cir)
.subckt TSPC_DFF D CLK Q vdd Wp=0.81u Wn=0.36u
    * First stage
    Mp1 N1 D vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 Q1 CLK N1 vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn1 Q1 D 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}

    * Second stage
    Mp3 Q2 CLK vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn2 N2 CLK 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn3 Q2 Q1 N2 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}

    * Third stage
    Mp4 Q3 Q2 vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn4 N3 Q2 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn5 Q3 CLK N3 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}

    * Output inverter
    X1 Q3 Q vdd INV
.ends TSPC_DFF

* Specified output load inverter - Wp/Wn = 20λ/10λ
.subckt LOAD_INV in out vdd
    X1 in out vdd INV_PARAM Wn=0.90u Wp=1.80u
.ends LOAD_INV

* Carry-gating cell - static CMOS (from carry_gate_static.cir)
.subckt CGATE_STATIC COUT0 MODE CIN1 vdd Wn=0.90u Wp=1.80u Wni=1.80u Wpi=3.60u
    X1 MODE MODE_bar vdd INV
    X2 COUT0 MODE_bar CIN1 vdd AND2 Wn={Wn} Wp={Wp} Wni={Wni} Wpi={Wpi}
.ends CGATE_STATIC

* Baseline Direct 8-bit CLA Adder - CLA0 carry-out connected directly to CLA1 carry-in
.subckt CLA8_BASE A0 A1 A2 A3 A4 A5 A6 A7 B0 B1 B2 B3 B4 B5 B6 B7 CIN S0 S1 S2 S3 S4 S5 S6 S7 COUT vdd
    XCLA0 A0 A1 A2 A3 B0 B1 B2 B3 CIN S0 S1 S2 S3 CMID vdd CLA4
    XCLA1 A4 A5 A6 A7 B4 B5 B6 B7 CMID S4 S5 S6 S7 COUT vdd CLA4
.ends CLA8_BASE

* Carry-gating cell - transmission gate + NMOS pull-down (from carry_gate_tg.cir)
.subckt CGATE_TG COUT0 MODE CIN1 vdd Wn=0.90u Wp=0.90u Wpd=0.36u
    X1 MODE MODE_bar vdd INV
    Mn1 CIN1 MODE_bar COUT0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mp1 CIN1 MODE COUT0 vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn2 CIN1 MODE 0 0 CMOSN W={Wpd} L=0.18u AS={0.45u*Wpd} PS={0.9u+2*Wpd} AD={0.45u*Wpd} PD={0.9u+2*Wpd}
.ends CGATE_TG

* SIMD-Reconfigurable 8-bit Adder - CLA0 -> static carry-gating cell -> CLA1
.subckt SIMD8 A0 A1 A2 A3 A4 A5 A6 A7 B0 B1 B2 B3 B4 B5 B6 B7 CIN MODE S0 S1 S2 S3 S4 S5 S6 S7 COUT0 COUT1 vdd
    XCLA0 A0 A1 A2 A3 B0 B1 B2 B3 CIN S0 S1 S2 S3 COUT0 vdd CLA4
    XGATE COUT0 MODE CIN1 vdd CGATE_STATIC
    XCLA1 A4 A5 A6 A7 B4 B5 B6 B7 CIN1 S4 S5 S6 S7 COUT1 vdd CLA4
.ends SIMD8
