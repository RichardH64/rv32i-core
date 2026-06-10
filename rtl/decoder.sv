module decoder(
   input  logic [31:0] instruction,

   output logic [4:0]  rs1_addr,
   output logic [4:0]  rs2_addr,
   output logic [4:0]  rd_addr,
   output logic [2:0]  funct3,
   output logic [6:0]  funct7,
   output logic [6:0]  opcode,

   output logic        reg_write,
   output logic        alu_src,
   output logic        mem_read,
   output logic        mem_write,
   output logic [1:0]  mem_to_reg,
   output logic        branch,
   output logic        jump,
   output logic        jalr,
   output logic [3:0]  alu_op,
   output logic        lui,
   output logic        auipc
);

   always_comb begin 
      funct7   = instruction[31:25];
      rs2_addr = instruction[24:20];
      rs1_addr = instruction[19:15];
      funct3   = instruction[14:12];
      rd_addr  = instruction[11:7];
      opcode   = instruction[6:0];
   end

   always_comb begin
      reg_write   = 1'b0;
      alu_src     = 1'b0;
      mem_read    = 1'b0;
      mem_write   = 1'b0;
      mem_to_reg  = 2'b00;
      branch      = 1'b0;
      jump        = 1'b0;
      jalr        = 1'b0;
      alu_op      = 4'b0000;
      lui         = 1'b0;
      auipc       = 1'b0;
      
      case (opcode)
         7'b0110011: begin   // R-type
         end
         7'b0010011: begin   // I-type arithmetic
         end
         7'b0000011: begin   // Loads
         end
         7'b0100011: begin   // Stores
         end
         7'b1100011: begin   // Branches
         end
         7'b1101111: begin   // JAL
         end
         7'b1100111: begin   // JALR
         end
         7'b0110111: begin   // LUI
         end
         7'b0010111: begin   // AUIPC
         end
      endcase
   end

endmodule