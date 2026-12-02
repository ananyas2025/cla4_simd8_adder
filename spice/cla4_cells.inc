* Gate-Level Cells - Inverter, NAND, AND2, OR2 and XOR2

* Reference inverter - Wn = 9 lambda, Wp = 23 lambda
.subckt INV in out vdd
    Mp out in vdd vdd CMOSP W=2.07u L=0.18u AS=0.9315p PS=5.04u AD=0.9315p PD=5.04u
    Mn out in 0 0 CMOSN W=0.81u L=0.18u AS=0.3645p PS=2.52u AD=0.3645p PD=2.52u
.ends INV

* Parameterised inverter
.subckt INV_PARAM in out vdd Wn=0.81u Wp=2.07u
    Mp out in vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn out in 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends INV_PARAM

* Two-input NAND
.subckt NAND2 A B Y vdd Wn=1.71u Wp=2.07u
    Mp1 Y A vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 Y B vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn1 Y A N1 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn2 N1 B 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends NAND2

* Two-input AND using NAND2 and inverter
.subckt AND2 A B Y vdd Wn=1.71u Wp=2.97u Wni=0.81u Wpi=2.07u
    X1 A B N1 vdd NAND2 Wn={Wn} Wp={Wp}
    X2 N1 Y vdd INV_PARAM Wn={Wni} Wp={Wpi}
.ends AND2

* Two-input XOR using transmission gates
.subckt XOR2 A B Y vdd Wn=0.27u Wp=0.45u
    X1 A A_bar vdd INV
    X2 B B_bar vdd INV

    Mp1 B A Y vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 B_bar A_bar Y vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mn1 Y A_bar B 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn2 Y A B_bar 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends XOR2

* Two-input OR using input inverters and NAND2
.subckt OR2 A B Y vdd Wn=1.71u Wp=2.07u
    X1 A A_bar vdd INV
    X2 B B_bar vdd INV
    X3 A_bar B_bar Y vdd NAND2 Wn={Wn} Wp={Wp}
.ends OR2

* Three-input NAND
.subckt NAND3 A B C Y vdd Wn=2.52u Wp=2.07u
    Mp1 Y A vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 Y B vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp3 Y C vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}

    Mn1 Y A N1 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn2 N1 B N2 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn3 N2 C 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends NAND3

* Four-input NAND
.subckt NAND4 A B C D Y vdd Wn=3.33u Wp=2.07u
    Mp1 Y A vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 Y B vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp3 Y C vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp4 Y D vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}

    Mn1 Y A N1 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn2 N1 B N2 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn3 N2 C N3 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn4 N3 D 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends NAND4

* Five-input NAND
.subckt NAND5 A B C D E Y vdd Wn=4.23u Wp=2.07u
    Mp1 Y A vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp2 Y B vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp3 Y C vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp4 Y D vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}
    Mp5 Y E vdd vdd CMOSP W={Wp} L=0.18u AS={0.45u*Wp} PS={0.9u+2*Wp} AD={0.45u*Wp} PD={0.9u+2*Wp}

    Mn1 Y A N1 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn2 N1 B N2 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn3 N2 C N3 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn4 N3 D N4 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
    Mn5 N4 E 0 0 CMOSN W={Wn} L=0.18u AS={0.45u*Wn} PS={0.9u+2*Wn} AD={0.45u*Wn} PD={0.9u+2*Wn}
.ends NAND5
