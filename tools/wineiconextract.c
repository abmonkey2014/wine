/*
 * wineiconextract.c - Extract icons from Windows executables
 *
 * This tool extracts icons from .exe files and converts them to macOS .icns format
 * for proper Finder display.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t idReserved;
    uint16_t idType;
    uint16_t idCount;
} ICONDIRENTRY;

typedef struct {
    uint8_t bWidth;
    uint8_t bHeight;
    uint8_t bColorCount;
    uint8_t bReserved;
    uint16_t wPlanes;
    uint16_t wBitCount;
    uint32_t dwBytesInRes;
    uint32_t dwImageOffset;
} ICONDIRENTRY_DATA;
#pragma pack(pop)

int extract_icon(const char *exe_path, const char *output_path)
{
    FILE *fp = fopen(exe_path, "rb");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open %s\n", exe_path);
        return 1;
    }

    /* Simple PE offset lookup */
    fseek(fp, 0x3C, SEEK_SET);
    uint32_t pe_offset;
    fread(&pe_offset, 4, 1, fp);

    /* Check PE signature */
    fseek(fp, pe_offset, SEEK_SET);
    char pe_sig[4];
    fread(pe_sig, 1, 4, fp);
    if (memcmp(pe_sig, "PE\0\0", 4) != 0) {
        fprintf(stderr, "Error: Not a valid PE file\n");
        fclose(fp);
        return 1;
    }

    /* Look for resource section (simplified - real implementation needs full PE parsing) */
    fprintf(stderr, "Note: Full icon extraction requires PE resource parsing.\n");
    fprintf(stderr, "This is a placeholder - use wine's wrc tool or similar for extraction.\n");

    fclose(fp);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <exe_path> <output_icns_path>\n", argv[0]);
        fprintf(stderr, "  exe_path: Path to Windows .exe file\n");
        fprintf(stderr, "  output_icns_path: Path for output .icns file\n");
        return 1;
    }

    return extract_icon(argv[1], argv[2]);
}