module regfile(
   input  logic        clk,
   input  logic        wrt_en,
   input  logic [4:0]  rs1_addr,
   input  logic [4:0]  rs2_addr,
   input  logic [4:0]  rd_addr,
   input  logic [31:0] rd_data,
   output logic [31:0] rs1_data,
   output logic [31:0] rs2_data        
);

   logic [31:0] regs[31:0];

   always_ff @( posedge clk) begin
      if (wrt_en && (rd_addr != 5'b0)) begin
         regs[rd_addr] <= rd_data;
      end
   end

   always_comb begin
      rs1_data = regs[rs1_addr];
      rs2_data = regs[rs2_addr];
   end
endmodule