module adder#(
    parameter seed1 = 8'b10110001,
    parameter seed2 = 8'b00111010,
    parameter seed3 = 8'b11010101,
    parameter seed4 = 8'b01101100,
    parameter seed5 = 8'b10011110
)(
    input clk,
    input rst,
    input [7:0] bn_p, bn_q, bn_r, bn_s,
    output t,
    output u
);
    wire p, q, r, s;

    BSNG #(
        .seed(seed1)
    ) sng_p (
        .clk(clk),
        .rst(rst),
        .bn(bn_p),
        .sn(p)
    );

    BSNG #(
        .seed(seed2)
    ) sng_q (
        .clk(clk),
        .rst(rst),
        .bn(bn_q),
        .sn(q)
    );

    BSNG #(
        .seed(seed3)
    ) sng_r (
        .clk(clk),
        .rst(rst),
        .bn(bn_r),
        .sn(r)
    );

    BSNG #(
        .seed(seed4)
    ) sng_s (
        .clk(clk),
        .rst(rst),
        .bn(bn_s),
        .sn(s)
    );

    add #(
        .seed(seed5)
    ) adder (
        .clk(clk),
        .rst(rst),
        .p(p),
        .q(q),
        .r(r),
        .s(s),
        .t(t),
        .u(u)
    );

endmodule
