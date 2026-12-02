`timescale 1ns/1ps

// Exhaustive checker; no GTKWave waveforms
module adder_tb;
    reg clk;
    reg [3:0] a4, b4;
    reg cin4;
    wire [3:0] sum4;
    wire cout4;

    reg [7:0] a8, b8;
    reg cin8, simd_mode;
    wire [7:0] sum8;
    wire [1:0] cout8;

    integer a, b, c, mode, errors;
    reg [4:0] expected4;
    reg [8:0] expected8;
    reg [4:0] expected_low, expected_high;

    cla4_registered dut4 (.clk(clk), .a(a4), .b(b4), .cin(cin4), .sum(sum4), .cout(cout4));
    simd_adder8_registered dut8 (
        .clk(clk),
        .a(a8), .b(b8), .cin(cin8), .simd_mode(simd_mode),
        .sum(sum8), .cout(cout8)
    );

    initial begin
        clk = 0;
        forever #5 clk = ~clk;
    end

    initial begin
        a4 = 0; b4 = 0; cin4 = 0;
        a8 = 0; b8 = 0; cin8 = 0; simd_mode = 0;
        errors = 0;
        // Exhaust all 4-bit operands and both carry-in values.
        for (a = 0; a < 16; a = a + 1)
            for (b = 0; b < 16; b = b + 1)
                for (c = 0; c < 2; c = c + 1) begin
                    a4 = a; b4 = b; cin4 = c;
                    // Wrappers sample operands on one edge and publish their
                    // result on the following edge.
                    @(posedge clk);
                    @(posedge clk); #1;
                    expected4 = a + b + c;
                    if ({cout4, sum4} !== expected4) begin
                        $display("CLA4 mismatch a=%h b=%h cin=%b got=%b_%h expected=%h",
                                 a4, b4, cin4, cout4, sum4, expected4);
                        errors = errors + 1;
                    end
                end

        // Exhaust all 8-bit operand pairs, carry-in, and both SIMD modes.
        for (a = 0; a < 256; a = a + 1)
            for (b = 0; b < 256; b = b + 1)
                for (c = 0; c < 2; c = c + 1)
                    for (mode = 0; mode < 2; mode = mode + 1) begin
                        a8 = a; b8 = b; cin8 = c; simd_mode = mode;
                        @(posedge clk);
                        @(posedge clk); #1;
                        expected_low = (a & 255) % 16 + (b & 255) % 16 + c;
                        if (mode == 0) begin
                            expected8 = a + b + c;
                            if ({cout8[1], sum8} !== expected8) begin
                                $display("SIMD8 mismatch mode=8 a=%h b=%h cin=%b", a8, b8, cin8);
                                errors = errors + 1;
                            end
                        end else begin
                            expected_high = ((a >> 4) & 15) + ((b >> 4) & 15);
                            if ({cout8[0], sum8[3:0]} !== expected_low[4:0] ||
                                {cout8[1], sum8[7:4]} !== expected_high[4:0]) begin
                                $display("SIMD8 mismatch mode=dual a=%h b=%h cin=%b", a8, b8, cin8);
                                errors = errors + 1;
                            end
                        end
                    end

        if (errors == 0) $display("PASS: exhaustive CLA4 and SIMD8 checks completed.");
        else $display("FAIL: %0d mismatches.", errors);
        $finish;
    end
endmodule
