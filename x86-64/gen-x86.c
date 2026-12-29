/**

REFERENCES:
[A] https://cdrdv2.intel.com/v1/dl/getContent/851063?fileName=325383-087-sdm-vol-2abcd.pdf
    Useful pages (PDF pages): 
    - 31  -> instruction format explanation
    - 37  -> A bit more about ModRM explanation
    - 103 -> how to understand the opcode tables.

*/
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

void put8(FILE *f, uint8_t value)
{
    fwrite(&value, 1, 1, f);
}

void put32(FILE *f, unsigned int value)
{
    put8(f,  value        & 0xFF);
    put8(f, (value >> 8)  & 0xFF);
    put8(f, (value >> 16) & 0xFF);
    put8(f, (value >> 24) & 0xFF);
}

enum r {
    r_eax =  0,
    r_ecx =  1,
    r_edx =  2,
    r_ebx =  3,
    r_esp =  4,
    r_ebp =  5,
    r_esi =  6,
    r_edi =  7,
};

enum mod {
    mod_indirect        = 0,
    mod_indirect_disp8  = 1,
    mod_indirect_disp32 = 2,
    mod_register        = 3,
};

uint8_t modrm(int reg, int rm, int mod)
{
    uint8_t result = 0;
    result = result | (mod & 0x3) << 6;
    result = result | (rm  & 0x7) << 3;
    result = result | (reg & 0x7) << 0;
    return result;
}

void mov_r32_r32(FILE *f, int rd, int rs)
{
    put8(f, 0x89);
    put8(f, modrm(rd, rs, mod_register));
}

void mov_r32_r32i(FILE *f, int rd, int rs)
{
    put8(f, 0x8B);
    put8(f, modrm(rs, rd, mod_indirect));
}

void mov_r32i_r32(FILE *f, int rd, int rs)
{
    put8(f, 0x89);
    put8(f, modrm(rd, rs, mod_indirect));
}

void mov_r32_imm32(FILE *f, int r, unsigned int imm)
{
    put8 (f, 0xB8 + r);
    put32(f, imm);
}

void call_r32(FILE *f, int r)
{
    put8(f, 0xFF);
    put8(f, modrm(r, 2, mod_register));
}

void call_r32i(FILE *f, int r)
{
    put8(f, 0xFF);
    put8(f, modrm(r, 2, mod_indirect));
}

int main(void)
{
    const char *output_file_path = "result.bin";
    FILE *output_file = fopen(output_file_path, "wb");
    if(!output_file) {
        fprintf(stderr, "error: failed to open %s\n", output_file_path);
        return -1;
    }

    // just a stub on calling 'puts' function using Sysv ABI
    int string_address = 0xFFFA;
    int puts_address = 0xFFFB;
    mov_r32_r32i(output_file, r_eax, r_edi);
    mov_r32i_r32(output_file, r_eax, r_edi);
    mov_r32_imm32(output_file, r_eax, 0xFF);

    call_r32i(output_file, r_eax);

    fclose(output_file);
}
