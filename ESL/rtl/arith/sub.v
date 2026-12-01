module sub#(
    parameter seed = 8'b01010111
)(
    input clk,
    input rst,
    input p,
    input q,
    input r,
    input s,
    output t,
    output u
);
    wire ps, qr;
    wire [7:0] bn = 8'b01000000;    // 64(in binary) =  0.5(in bipolar)
    wire bias;
    reg sel;

    // 分母 u 的補償位元流
    BSNG #(
        .seed(seed)
    ) sng_sel (
        .clk(clk),
        .rst(rst),
        .bn(bn),
        .sn(bias)
    );
    assign u = bias ^ q ^ s;

    // 分子 t 的乘積項
    assign ps = p ^ s;
    assign qr = ~(q ^ r);

    // 選擇線與分子 MUX 輸出
    always @(posedge clk) begin
        if (rst)
            sel <= 1'b0;
        else
            sel <= ~sel;
    end

    MUX_2x1 mux(
        .in0(ps),
        .in1(qr),
        .out(t),
        .sel(sel)
    );

endmodule
