# CREDITS_INFO Section Analysis

## Section Header
- **Offset**: 0x1721fb6
- **Directory Count**: 154 entries
- **Section Size**: 2515 bytes (0x9d3)
- **End Offset**: 0x1722989

## Format Structure
- Header: 8 bytes
  - `uint32_t count` (154)
  - `uint32_t size` (2515)
- Data: Null-terminated strings with embedded color/format tags
  - Tag format: `<C=N>` where N appears to be a color/style code
  - `C=7`: Section headers (larger font, titles)
  - `C=4`: Body text (names, companies, regular text)
  - Strings are null-terminated (`\x00`)
  - Multiple null bytes between sections

## Content Analysis

The credits contain:

### Production Companies
- **BRASOFT STUDIOS** - Production
- **CONTINUUM ENTERTAINMENT** - Development

### BRASOFT Team
- **José Carlos Vilar** - Presidente
- **Roberto Martins** - Diretor Comercial
- **Fernando J. W. Steler** - Gerente de Produto
- **Alex Oliver** - Engenheiro de Som
- **Ginga Interativa, Macchina1, Fábio Luiz** - Abertura Brasoft Studios

### CONTINUUM Team
- **Alexandre Vrubel** - Coordenação do Projeto, Design, Programação
- **Daniel Rodrigues Dolzan** - Design, Programação
- **Henry Tanaka Baggio** - Design, Programação
- **Rodrigo Otávio Dal'Asta** - Instalador e Bibliotecas, Arte Gráfica, Arte Sonora
- **Rafael Pereira Dubiela** - Arte Gráfica
- **Rafael Rodrigues Dolzan** - Arte Gráfica, Arte Sonora, Manual OnLine

### Special Mentions
- **Embalagem, revisão e controle de qualidade**: Substantivo Editorial Ltda.
- **Dedicatória**: José Luiz "Jokka" Neuwald Junior (1979-2002)
- **Legal**: © 2002 Endemol Entertainment International B.V., licensed by TV Globo Ltda.

## Character Encoding
- Latin-1 (ISO-8859-1) encoding
- Portuguese characters: `é`, `ç`, `ã`, `õ`, etc.
- Copyright symbol: `\x81`

## String Formatting
Strings appear to use a simple markup system:
- `<C=7>` - Highlighted section titles
- `<C=4>` - Normal text
- Null bytes separate strings
- Multiple consecutive nulls indicate section breaks
