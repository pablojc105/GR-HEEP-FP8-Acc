# GR-HEEP — Integración de Coprocesador de Suma/Resta FP8 (CV-X-IF)

[🇬🇧 English](#english-version) · 🇪🇸 Español

Este repositorio contiene el fork de **[GR-HEEP](https://github.com/x-heep/GR-HEEP)** (basado en la plataforma RISC-V abierta **X-HEEP**) adaptado para integrar y validar un coprocesador hardware de adición y sustracción en formato **FP8** (`E4M3` y `E5M2`) mediante la interfaz estandarizada **CORE-V eXtension Interface (CV-X-IF)**.

Este trabajo forma parte del Trabajo de Fin de Máster: *"Diseño, caracterización e integración de un coprocesador de suma FP8 en un SoC RISC-V basado en hardware abierto"* (Pablo Jiménez Carretero, UCLM, 2026)[cite: 4, 31].

* **Repositorio del operador FP8 aislado (RTL, `pytest` + Verilator CI):** [`fp8_operator`](https://github.com/pablojc105/fp8_operator.git)
* **Upstream base:** [`x-heep/GR-HEEP`](https://github.com/x-heep/GR-HEEP) y [`esl-epfl/xif_copro`](https://github.com/esl-epfl/xif_copro)[cite: 47, 56]

---

## Arquitectura de integración

La integración acopla estrechamente (*tightly-coupled*) las unidades combinacionales FP8 al núcleo RISC-V **`cv32e40px`** sin modificar el *datapath* interno de la CPU, reutilizando y adaptando el *wrapper* **`xif_copro`** sobre la interfaz **CV-X-IF**[cite: 15, 56, 59]:

* **Núcleo CPU:** `cv32e40px` (habilitado en la generación del MCU vía `mcu-gen-config.py`)[cite: 56, 58].
* **Coprocesador:** `xif_copro` (`predecoder`, `decoder`, `cntrl`, `regfile` y `ex_stage`)[cite: 57].
* **Unidades aritméticas integradas:** `fp8_e4m3_adder` y `fp8_e5m2_adder` (versiones combinacionales basadas en sumadores de prefijo paralelo *Kogge-Stone*, latencia de `0` ciclos adicionales en `ex_stage`).
* **Mapeo de operandos:** se emplea el byte menos significativo (`[7:0]`) de `operand_a_i` y `operand_b_i` (32 bits) y se devuelve el resultado FP8 extendido con ceros a 32 bits[cite: 59].

---

## Cambios realizados sobre `GR-HEEP` / `xif_copro`

1. **Automatización e importación de dependencias**[cite: 58]
   * Añadido `xif_copro.vendor.hjson` apuntando a `https://github.com/esl-epfl/xif_copro.git` (`target_dir: hw/vendor/xif_copro`, `rev: main`).
   * Ubicados los módulos SystemVerilog del sumador FP8 en `hw/vendor/xif_copro/hw/fp8/`.
   * Actualizado el manifiesto FuseSoC `x_if_copro.core` para incluir las fuentes RTL FP8.
   * Registrado el soporte X-IF y el núcleo `cv32e40px` en `mcu-gen-config.py`.

2. **Decodificación y etapa de ejecución (`xif_copro`)**[cite: 58, 59]
   * `xif_copro_pkg.sv`: ampliación de la enumeración de operaciones con `FP8_E4M3ADD` y `FP8_E5M2ADD`.
   * `xif_copro_instruction_pkg.sv`: definición de patrones de bits y máscaras para ambas instrucciones *custom*.
   * `xif_copro_predecoder.sv`: actualizado `NUM_INSTR = 3` y añadidos los descriptores `offload_instr_t` para `FP8_E4M3ADD` y `FP8_E5M2ADD` (`accept: 1`, `loadstore: 0`, `writeback: 1`, `use_gprs: 2'b10`).
   * `xif_copro_ex_stage.sv`: instanciación de `fp8_e4m3_adder` y `fp8_e5m2_adder` y selección en el multiplexor `result_o`.

3. **Software de validación (C + *inline assembly*)**[cite: 61, 62, 124]
   * Aplicación de prueba que emite las instrucciones *custom-0* mediante `.insn r` y compara las salidas por UART frente a los valores de referencia calculados con la librería extendida `fplib`.

---

## Instrucciones *custom* RISC-V (Tipo R)

Ambas operaciones utilizan el opcode **`0x2B`** (`custom-0`) y `funct3 = 0x7`:[cite: 61, 124]

| Operación | `opcode` | `funct3` | `funct7` | Codificación (`.insn`) |
| :--- | :---: | :---: | :---: | :--- |
| **FP8 E4M3 Add** | `0x2B` | `0x7` | `0x03` | `.insn r 0x2B, 0x7, 0x03, %0, %1, %2` |
| **FP8 E5M2 Add** | `0x2B` | `0x7` | `0x01` | `.insn r 0x2B, 0x7, 0x01, %0, %1, %2` |

Ejemplo en C (`inline assembly`):[cite: 61, 62, 124]

```c
static inline uint32_t xfp8e4m3(uint32_t a, uint32_t b) {
    uint32_t result;
    asm volatile (
        ".insn r 0x2B, 0x7, 0x03, %0, %1, %2"
        : "=r" (result)
        : "r" (a), "r" (b)
    );
    return result;
}

static inline uint32_t xfp8e5m2(uint32_t a, uint32_t b) {
    uint32_t result;
    asm volatile (
        ".insn r 0x2B, 0x7, 0x01, %0, %1, %2"
        : "=r" (result)
        : "r" (a), "r" (b)
    );
    return result;
}
```

## English version

🇬🇧 English · [🇪🇸 Español](#gr-heep--integración-de-coprocesador-de-sumaresta-fp8-cv-x-if)

This repository contains a fork of **[GR-HEEP](https://github.com/x-heep/GR-HEEP)** (based on the open-source RISC-V platform **X-HEEP**), adapted to integrate and validate an **FP8** (`E4M3` and `E5M2`) hardware addition and subtraction coprocessor through the standardized **CORE-V eXtension Interface (CV-X-IF)**.

This work is part of the master's thesis: *"Design, characterization, and integration of an FP8 addition coprocessor in an open-hardware RISC-V SoC"* (Pablo Jiménez Carretero, UCLM, 2026)[cite: 4, 31].

* **Standalone FP8 operator repository (RTL, `pytest` + Verilator CI):** [`fp8_operator`](https://github.com/pablojc105/fp8_operator.git)
* **Upstream projects:** [`x-heep/GR-HEEP`](https://github.com/x-heep/GR-HEEP) and [`esl-epfl/xif_copro`](https://github.com/esl-epfl/xif_copro)[cite: 47, 56]

---

## Integration architecture

The integration tightly couples the combinational FP8 units to the **`cv32e40px`** RISC-V core without modifying the CPU's internal datapath, reusing and adapting the **`xif_copro`** wrapper over the **CV-X-IF** interface[cite: 15, 56, 59]:

* **CPU core:** `cv32e40px` (enabled during MCU generation via `mcu-gen-config.py`)[cite: 56, 58].
* **Coprocessor:** `xif_copro` (`predecoder`, `decoder`, `cntrl`, `regfile`, and `ex_stage`)[cite: 57].
* **Integrated arithmetic units:** `fp8_e4m3_adder` and `fp8_e5m2_adder` (combinational implementations based on parallel-prefix *Kogge-Stone* adders, with `0` additional cycles of latency in `ex_stage`).
* **Operand mapping:** the least significant byte (`[7:0]`) of the 32-bit `operand_a_i` and `operand_b_i` is used, and the FP8 result is zero-extended to 32 bits[cite: 59].

---

## Changes to `GR-HEEP` / `xif_copro`

1. **Dependency automation and import**[cite: 58]
   * Added `xif_copro.vendor.hjson` pointing to `https://github.com/esl-epfl/xif_copro.git` (`target_dir: hw/vendor/xif_copro`, `rev: main`).
   * Added the FP8 adder SystemVerilog modules under `hw/vendor/xif_copro/hw/fp8/`.
   * Updated the FuseSoC `x_if_copro.core` manifest to include the FP8 RTL sources.
   * Registered X-IF support and the `cv32e40px` core in `mcu-gen-config.py`.

2. **Decoding and execution stage (`xif_copro`)**[cite: 58, 59]
   * `xif_copro_pkg.sv`: extended the operation enumeration with `FP8_E4M3ADD` and `FP8_E5M2ADD`.
   * `xif_copro_instruction_pkg.sv`: defined bit patterns and masks for both custom instructions.
   * `xif_copro_predecoder.sv`: set `NUM_INSTR = 3` and added `offload_instr_t` descriptors for `FP8_E4M3ADD` and `FP8_E5M2ADD` (`accept: 1`, `loadstore: 0`, `writeback: 1`, `use_gprs: 2'b10`).
   * `xif_copro_ex_stage.sv`: instantiated `fp8_e4m3_adder` and `fp8_e5m2_adder` and selected their outputs in the `result_o` multiplexer.

3. **Validation software (C + *inline assembly*)**[cite: 61, 62, 124]
   * Test application that emits custom-0 instructions using `.insn r` and compares UART output against reference values calculated with the extended `fplib` library.

---

## Custom RISC-V instructions (R-type)

Both operations use opcode **`0x2B`** (`custom-0`) and `funct3 = 0x7`:[cite: 61, 124]

| Operation | `opcode` | `funct3` | `funct7` | Encoding (`.insn`) |
| :--- | :---: | :---: | :---: | :--- |
| **FP8 E4M3 Add** | `0x2B` | `0x7` | `0x03` | `.insn r 0x2B, 0x7, 0x03, %0, %1, %2` |
| **FP8 E5M2 Add** | `0x2B` | `0x7` | `0x01` | `.insn r 0x2B, 0x7, 0x01, %0, %1, %2` |

Example in C (*inline assembly*):[cite: 61, 62, 124]

```c
static inline uint32_t xfp8e4m3(uint32_t a, uint32_t b) {
    uint32_t result;
    asm volatile (
        ".insn r 0x2B, 0x7, 0x03, %0, %1, %2"
        : "=r" (result)
        : "r" (a), "r" (b)
    );
    return result;
}

static inline uint32_t xfp8e5m2(uint32_t a, uint32_t b) {
    uint32_t result;
    asm volatile (
        ".insn r 0x2B, 0x7, 0x01, %0, %1, %2"
        : "=r" (result)
        : "r" (a), "r" (b)
    );
    return result;
}
```