module kogge_stone_adder_8b (
    input  logic [7:0] a_i,
    input  logic [7:0] b_i,
    input  logic       op_i,   // 0: suma, 1: resta
    output logic [7:0] sum_o,
    output logic       c_o
);

    // 1. Preparación de operandos
    logic [7:0] b_mux;
    logic       cin;
    assign b_mux = op_i ? ~b_i : b_i;
    assign cin   = op_i;

    // 2. Etapa 0: Generación base
    logic [7:0] g0, p0;
    assign g0 = a_i & b_mux;
    assign p0 = a_i ^ b_mux;

    // 3. Árbol de Prefijos con inyección homógena de cin
    
    // --- ETAPA 1 (Distancia 1) ---
    logic [7:0] g1, p1;
    // El bit 0 combina directamente con cin
    assign g1[0] = g0[0] | (p0[0] & cin);
    assign p1[0] = p0[0];
    
    genvar i;
    generate
        for (i = 1; i < 8; i++) begin : etapa1
            assign g1[i] = g0[i] | (p0[i] & g0[i-1]);
            assign p1[i] = p0[i] & p0[i-1];
        end
    endgenerate

    // --- ETAPA 2 (Distancia 2) ---
    logic [7:0] g2, p2;
    assign g2[0] = g1[0];
    assign p2[0] = p1[0];
    // CORRECCIÓN: El bit 1 combina con el bit 0 (que ya tiene cin)
    assign g2[1] = g1[1] | (p1[1] & g1[0]);
    assign p2[1] = p1[1] & p1[0];
    // CORRECCIÓN: El bit 2 combina con el bit 0 para absorber cin a través de la red
    assign g2[2] = g1[2] | (p1[2] & g1[0]);
    assign p2[2] = p1[2] & p1[0];
    
    generate
        for (i = 3; i < 8; i++) begin : etapa2
            assign g2[i] = g1[i] | (p1[i] & g1[i-2]);
            assign p2[i] = p1[i] & p1[i-2];
        end
    endgenerate

    // --- ETAPA 3 (Distancia 4) ---
    logic [7:0] g3, p3;
    // Los bits 0, 1 y 2 pasan directo
    assign g3[2:0] = g2[2:0];
    assign p3[2:0] = p2[2:0];
    // CORRECCIÓN: Los bits 3, 4, 5, 6 se asocian retrocediendo hasta alcanzar la influencia de g2[0]
    assign g3[3] = g2[3] | (p2[3] & g2[0]);
    assign p3[3] = p2[3] & p2[0];
    
    generate
        for (i = 4; i < 8; i++) begin : etapa3
            assign g3[i] = g2[i] | (p2[i] & g2[i-4]);
            assign p3[i] = p2[i] & p2[i-4];
        end
    endgenerate

    // 4. Post-procesamiento y extracción de acarreos
    logic [7:0] c;
    assign c[0]   = cin;
    assign c[7:1] = g3[6:0];

    assign sum_o = p0 ^ c;
    assign c_o   = g3[7];

endmodule
