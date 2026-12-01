module BSNG #(
    parameter seed = 8'b10110001
)(
    input clk,
    input rst,
    input [7:0] bn,
    output sn
    );

    wire [7:0] lfsr_q;
    wire [7:0] blfsr_q;

    wire cmp, nor_res, nand_res, or_res, and_res;

    LFSR8 #(
        .seed(seed)
    ) lfsr ( 
        .clk(clk), 
        .rst(rst), 
        .LFSR(lfsr_q), 
        .BLFSR(blfsr_q) 
    );

    assign cmp      = (bn[6:0] >= lfsr_q[6:0]);
    assign nor_res  = ~(blfsr_q[7] | bn[7]);
    assign or_res   = cmp | nor_res;
    assign nand_res = ~(blfsr_q[7] & bn[7]);
    assign and_res  = or_res & nand_res;

    assign sn = and_res;

endmodule
