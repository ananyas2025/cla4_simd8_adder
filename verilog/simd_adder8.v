`timescale 1ns/1ps

// Two 4-bit CLA slices form either one 8-bit adder or two independent lanes.
// cout[0] is the low-slice carry; cout[1] is the high-slice/final carry.
module simd_adder8 (
    input wire [7:0] a,
    input wire [7:0] b,
    input wire cin,
    input wire simd_mode, // 0: one 8-bit sum; 1: two independent 4-bit sums
    output wire [7:0] sum,
    output wire [1:0] cout
);
    wire carry_low;
    wire carry_into_high;

    cla4 u_low (
        .a(a[3:0]), .b(b[3:0]), .cin(cin),
        .sum(sum[3:0]), .cout(carry_low)
    );

    // This mux is the required carry-gating cell. In dual-lane mode the
    // upper slice starts with carry-in zero, so the lanes do not interact.
    assign carry_into_high = simd_mode ? 1'b0 : carry_low;
    cla4 u_high (
        .a(a[7:4]), .b(b[7:4]), .cin(carry_into_high),
        .sum(sum[7:4]), .cout(cout[1])
    );
    assign cout[0] = carry_low;
endmodule

// Registered one-cycle wrapper, matching the timing convention of cla4_registered.
module simd_adder8_registered (
    input wire clk,
    input wire [7:0] a,
    input wire [7:0] b,
    input wire cin,
    input wire simd_mode,
    output reg [7:0] sum,
    output reg [1:0] cout
);
    reg [7:0] a_q, b_q;
    reg cin_q, simd_mode_q;
    wire [7:0] sum_c;
    wire [1:0] cout_c;

    always @(posedge clk) begin
        a_q <= a;
        b_q <= b;
        cin_q <= cin;
        simd_mode_q <= simd_mode;
        sum <= sum_c;
        cout <= cout_c;
    end

    simd_adder8 u_simd (
        .a(a_q), .b(b_q), .cin(cin_q), .simd_mode(simd_mode_q),
        .sum(sum_c), .cout(cout_c)
    );
endmodule
