`timescale 1ns/1ps

// Four-bit combinational carry-lookahead adder.
module cla4 (
    input wire [3:0] a,
    input wire [3:0] b,
    input wire cin,
    output wire [3:0] sum,
    output wire cout
);
    wire [3:0] p;
    wire [3:0] g;
    wire [4:0] c;

    assign p = a ^ b;
    assign g = a & b;
    assign c[0] = cin;

    // Expanded lookahead equations
    assign c[1] = g[0] | (p[0] & c[0]);
    assign c[2] = g[1] | (p[1] & g[0]) |
                  (p[1] & p[0] & c[0]);
    assign c[3] = g[2] | (p[2] & g[1]) |
                  (p[2] & p[1] & g[0]) |
                  (p[2] & p[1] & p[0] & c[0]);
    assign c[4] = g[3] | (p[3] & g[2]) |
                  (p[3] & p[2] & g[1]) |
                  (p[3] & p[2] & p[1] & g[0]) |
                  (p[3] & p[2] & p[1] & p[0] & c[0]);

    assign sum = p ^ c[3:0];
    assign cout = c[4];
endmodule

// Timing wrapper for one-cycle input-to-output behavior.
// Inputs are sampled at one rising edge; the result is captured at the next.
module cla4_registered (
    input wire clk,
    input wire [3:0] a,
    input wire [3:0] b,
    input wire cin,
    output reg [3:0] sum,
    output reg cout
);
    reg [3:0] a_q, b_q;
    reg cin_q;
    wire [3:0] sum_c;
    wire cout_c;

    always @(posedge clk) begin
        a_q <= a;
        b_q <= b;
        cin_q <= cin;
        sum <= sum_c;
        cout <= cout_c;
    end

    cla4 u_cla4 (.a(a_q), .b(b_q), .cin(cin_q), .sum(sum_c), .cout(cout_c));
endmodule
