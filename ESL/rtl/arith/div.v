module div(
    input p,
    input q,
    input r,
    input s,
    output t,
    output u
);
    assign t = p ^ s;
    assign u = q ^ r;

endmodule