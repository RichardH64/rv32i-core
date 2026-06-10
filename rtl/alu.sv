module alu(
   input  logic [3:0]  alu_op,
   input  logic [31:0] rs1,
   input  logic [31:0] rs2,
   output logic [31:0] rd,
   output logic        zero
);

   typedef enum logic [3:0] {
      ALU_ADD  = 4'b0000,
      ALU_SUB  = 4'b1000,
      ALU_XOR  = 4'b0100,
      ALU_OR   = 4'b0110,
      ALU_AND  = 4'b0111,
      ALU_SLL  = 4'b0001,
      ALU_SRL  = 4'b0101,
      ALU_SRA  = 4'b1101,
      ALU_SLT  = 4'b0010,
      ALU_SLTU = 4'b0011
   } alu_op_e;

   always_comb begin
      case (alu_op)
         ALU_ADD: rd = rs1 + rs2;
         ALU_SUB: rd = rs1 - rs2;
         ALU_XOR: rd = rs1 ^ rs2;
         ALU_OR:  rd = rs1 | rs2;
         ALU_AND: rd = rs1 & rs2;
         ALU_SLL: rd = rs1 << rs2[4:0];
         ALU_SRL: rd = rs1 >> rs2[4:0];
         ALU_SRA: rd = $signed(rs1) >>> $signed(rs2[4:0]);
         ALU_SLT: rd = ($signed(rs1) < $signed(rs2)) ? 1 : 0;
         ALU_SLTU: rd = (rs1 < rs2) ? 1 : 0;
         default: rd = 32'b0; 
      endcase

      zero = (rd == 32'h0);
   end

endmodule