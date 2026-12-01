module LFSR8#(
    parameter seed = 8'b10110001
)(
    input clk,
    input rst,
    output reg [7:0] LFSR,
    output wire [7:0] BLFSR
    );

    wire feedback = LFSR[7] ^ LFSR[5] ^ LFSR[4] ^ LFSR[3];

    always @(posedge clk) begin
        if (rst) // 
            LFSR <= seed;
        else begin
            LFSR <= {LFSR[6:0], feedback};
        end
    end
    assign BLFSR = ~LFSR;
endmodule
