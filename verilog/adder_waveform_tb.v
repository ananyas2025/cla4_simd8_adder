`timescale 1ns/1ps

// Short, readable waveform cases for GTKWave demo
module adder_waveform_tb;
    reg clk;
    reg [3:0] a4, b4;
    reg cin4;
    wire [3:0] sum4;
    wire cout4;

    reg [7:0] a8, b8;
    reg cin8, simd_mode;
    wire [7:0] sum8;
    wire [1:0] cout8;

    cla4_registered u_cla4 (.clk(clk), .a(a4), .b(b4), .cin(cin4), .sum(sum4), .cout(cout4));
    simd_adder8_registered u_simd (
        .clk(clk),
        .a(a8), .b(b8), .cin(cin8), .simd_mode(simd_mode),
        .sum(sum8), .cout(cout8)
    );

    initial begin
        clk = 0;
        forever #5 clk = ~clk;
    end

    initial begin
        $dumpfile("adder_waveform.vcd");
        $dumpvars(0, adder_waveform_tb);

        a4=0; b4=0; cin4=0;
        a8=0; b8=0; cin8=0; simd_mode=0;

        @(negedge clk);
        a4=4'h9; b4=4'h6; cin4=0;

        @(negedge clk);
        cin4=1;

        @(negedge clk);
        a8=8'h0F; b8=8'h01; cin8=0; simd_mode=0;

        @(negedge clk);
        simd_mode=1;

        @(negedge clk);
        a8=8'hF0; b8=8'h10; simd_mode=1;
        
        @(negedge clk);
        #1;
        $finish;
    end
endmodule
