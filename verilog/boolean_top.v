`timescale 1ns/1ps

module boolean_top (
    input  wire clk,
    input  wire [15:0] sw,
    input  wire [2:0]  btn,
    output wire [15:0] led
);
    wire [7:0] sum8_q;
    wire [1:0] cout8_q;
    wire [3:0] sum4_q;
    wire cout4_q;
    reg [1:0] display_ctrl_d1, display_ctrl_d2;
    wire [7:0] shown_sum;
    wire shown_carry0, shown_carry1;

    simd_adder8_registered u_simd (
        .clk(clk), .a(sw[7:0]), .b(sw[15:8]), .cin(btn[0]), .simd_mode(btn[1]),
        .sum(sum8_q), .cout(cout8_q)
    );
    cla4_registered u_cla4 (
        .clk(clk), .a(sw[3:0]), .b(sw[11:8]), .cin(btn[0]),
        .sum(sum4_q), .cout(cout4_q)
    );

    // Delay the display selection two edges to align it with the two-bank wrapper's registered result.
    always @(posedge clk) begin
        display_ctrl_d1 <= {btn[2], btn[1]};
        display_ctrl_d2 <= display_ctrl_d1;
    end

    assign shown_sum = display_ctrl_d2[1] ? sum8_q : {4'b0000, sum4_q};
    assign shown_carry0 = display_ctrl_d2[1] ? cout8_q[0] : cout4_q;
    assign shown_carry1 = display_ctrl_d2[1] ? cout8_q[1] : 1'b0;

    assign led[7:0] = shown_sum;
    assign led[8] = shown_carry0;
    assign led[9] = shown_carry1;
    assign led[10] = display_ctrl_d2[0]; // SIMD mode associated with shown result
    assign led[11] = display_ctrl_d2[1]; // 1: SIMD8, 0: CLA4
    assign led[12] = 1'b0;
    assign led[15:13] = 3'b000;
endmodule
