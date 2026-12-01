module multi(
    input p,
    input q,
    input r,
    input s,
    output t,
    output u
);
    assign t = p ^ r;
    assign u = q ^ s;

endmodule