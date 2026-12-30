# Assets status (2026-12-30)
- DATs extraidos: BBB 24.261.121, MUSIC 9.270.460, SOUND 23.654.868 bytes.
- Secoes BBB.DAT sao tabelas de indice (id/offset/len), payload em outro lugar; texto nao aparece em strings (codificado/comprimido).
- SOUND: PCM 16-bit 22050Hz indicado. MUSIC: 40 faixas candidatas, encoding aberto.
- Proximo passo: ler Paf.cpp descompilado (engine) para decodificar formato, em vez de chutar pelo binario dos assets.
