# BBB 2002 Font Text Rendering Report

## Repository Status
- **Repo**: `~/workspace/bbb-2002` (BBB 2002 decomp)
- **Revision**: rc0 r17

## Font System Overview

### Font Metrics
| Property | Value |
|----------|-------|
| Glyph Width | 9 pixels |
| Glyph Height | 11 pixels |
| Glyph Count | 178 |
| Bits Per Pixel | 1 (monochrome) |
| Bytes Per Glyph | 13 |

### Key Files
- `src/font.h` - Font rendering header/interface
- `src/font.c` - Font rendering implementation
- `tools/menu_ppm.c` - Test renderer producing PPM output

## Font Rendering Architecture

**FontContext Structure:**
```c
typedef struct {
    const uint8_t *data;        /* Pointer to FONT section data */
    uint32_t size;              /* Section size */
    const uint8_t *width_table; /* Width table (178 entries) */
    const uint8_t *glyph_data;  /* Glyph bitmap data */
    bool loaded;                /* Font loaded flag */
} FontContext;
```

**Rendering Functions:**
- `font_init()` / `font_shutdown()` - Lifecycle management
- `font_load()` - Loads from DAT "FONT" section
- `font_render_glyph()` - Renders single glyph to framebuffer (1bpp→8bpp)
- `font_render_text()` - Renders ASCII string (maps char-32 to glyph index)

## PPM Test Implementation

`tools/menu_ppm.c` demonstrates:
1. Loading background from `extracted/sprites/graph-0.ppm`
2. 640x480 RGB framebuffer
3. Simple built-in font (hardcoded glyphs for Portuguese menu text)
4. Outputs `extracted/menu.ppm`

**Sample Output Text:**
- "Menu Principal" (title)
- "Jogar", "Continuar Jogo", "Ajuda", "Creditos", "Sair do Jogo" (menu items)

## Compilation & Run

```bash
cd ~/workspace/bbb-2002/tools
gcc -o menu_ppm menu_ppm.c
./menu_ppm
# Output: extracted/menu.ppm (640x480)
```

## Glyph Data Format
- 1bpp packed MSB-first
- Scanline-major order (9×11 = 99 bits = 13 bytes per glyph)
- Bit index: `byte = (row*9 + col) / 8`, `bit = 7 - ((row*9 + col) % 8)`

## DAT Integration
Font loaded from primary DAT file via `dat_find_section(DAT_TYPE_PRIMARY, "FONT", &offset, &size)`.