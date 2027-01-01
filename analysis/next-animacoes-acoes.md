# Análise do render da casa (port BBB 2002)

## 1. Comportamento observado no código

O render da casa funciona assim:

- `house_render_init()` inicializa fonte e visão da casa, além de guardar `previous_x`, `previous_y`, `facing = 6` e `flipped = false` para cada participante.
- `house_render_update(dt)` apenas acumula `animation_time`.
- `house_render_frame()`:
  1. limpa a janela;
  2. prepara e desenha o fundo;
  3. ordena participantes por `y` para pintura traseira-para-frente;
  4. ordena props por `y`;
  5. para cada participante, desenha props com `y <= p->y` antes do ator;
  6. desenha sombra;
  7. calcula `dx = p->x - previous_x[i]` e `dy = p->y - previous_y[i]`;
  8. usa `frame = 6` por padrão;
  9. se `p->state == PARTICIPANT_STATE_WALKING`:
     - atualiza `facing[i]` com base em `dx`, `dy`;
     - atualiza `flipped[i] = dx < 0`;
     - calcula `frame = 36 + ((int)(animation_time * 8) % 4) * 9 + facing[i]`;
  10. chama `artwork_actor_scaled(i % 12, frame, sx, sy, walking && flipped[i], scale)`;
  11. atualiza `previous_x[i]`, `previous_y[i]`;
  12. desenha props restantes;
  13. aplica iluminação de noite/entardecer;
  14. desenha labels com anti-colisão.

Conclusão principal: **o render só possui animação explícita para caminhada**. Fora desse estado, todos os participantes usam o frame estático `6`.

## 2. Frames existentes observados

### Frame estático

| Frame | Uso observado |
|---|---|
| `6` | Pose padrão para qualquer estado que não seja `PARTICIPANT_STATE_WALKING` |

### Animação de caminhada

Fórmula observada:

```c
frame = 36 + ((int)(animation_time * 8) % 4) * 9 + facing[i];
```

Ciclos de animação:

| Ciclo | Base |
|---|---|
| 0 | `36 + facing` |
| 1 | `45 + facing` |
| 2 | `54 + facing` |
| 3 | `63 + facing` |

Direções (`facing`) observadas:

| facing | Condição no código | Interpretação inferida |
|---|---|---|
| `0` | `dy < 0 && dx == 0` | cima |
| `1` | `dy < 0 && dx != 0` | cima-diagonal |
| `3` | `dy == 0` | horizontal |
| `5` | `dy > 0 && dx != 0` | baixo-diagonal |
| `6` | `dy > 0 && dx == 0` | baixo |

Orientação horizontal é resolvida por `flipped[i] = dx < 0`.

Portanto, o conjunto animado observado é:

```text
{36,37,39,41,42,
 45,46,48,50,51,
 54,55,57,59,60,
 63,64,66,68,69}
```

A variante visual do ator é `i % 12`, independente da ação.

## 3. Limitação importante

O render atual **não recebe nem interpreta ações** como dormir, comer, academia, piscina, abraçar ou conversar. Ele só distingue:

- `PARTICIPANT_STATE_WALKING`;
- qualquer outro estado, usando frame `6`.

Assim, qualquer mapeamento de ações para poses é uma **proposta de integração**, não algo já existente no código. Também não há evidência no trecho fornecido de frames dedicados a essas ações; por isso, a proposta abaixo reutiliza apenas frames observados.

## 4. Proposta de mapeamento ação -> pose existente

Princípio geral:

1. Se o participante estiver se deslocando até o alvo, usar a animação de caminhada existente.
2. Se o participante estiver parado executando a ação, usar o frame estático `6`.
3. Orientar o ator para o alvo, interlocutor ou objeto quando possível.
4. Não gerar imagens; reutilizar frames já existentes.
5. Se não houver pose específica, cair para frame `6`.

### Tabela principal

| Ação | Estado de movimento | Pose/frame proposto | Orientação proposta | Fallback |
|---|---|---|---|---|
| Dormir | Caminhando até cama/quarto | `36 + 9*ciclo + facing` | Para a cama/alvo | Frame `6` |
| Dormir | Parado na cama | Frame `6` | `facing = 6` (inferência: pose neutra/baixo) | Frame `6` |
| Comer | Caminhando até mesa/comida | `36 + 9*ciclo + facing` | Para mesa/objeto | Frame `6` |
| Comer | Parado comendo | Frame `6` | Para mesa/objeto | Frame `6` |
| Academia | Caminhando até aparelho | `36 + 9*ciclo + facing` | Para aparelho | Frame `6` |
| Academia | Parado/exercício | Frame `6` (inferência: não há pose de exercício observada) | Para aparelho | Frame `6`; opcionalmente congelar um frame de caminhada |
| Piscina | Caminhando até piscina/borda | `36 + 9*ciclo + facing` | Para piscina/borda | Frame `6` |
| Piscina | Parado/na água | Frame `6` | Para piscina/borda | Frame `6` |
| Abracar | Caminhando até outro participante | `36 + 9*ciclo + facing` | Para o alvo | Frame `6` |
| Abracar | Parado/abraço | Frame `6` para ambos | Facing mútuo (inferência) | Frame `6` |
| Conversar | Caminhando até interlocutor | `36 + 9*ciclo + facing` | Para o alvo | Frame `6` |
| Conversar | Parado conversando | Frame `6` | Facing mútuo (inferência) | Frame `6` |

### Observações sobre a tabela

- Para ações estacionárias, o único frame estático observado é `6`.
- Para deslocamento, a única animação observada é a de caminhada.
- A orientação para alvo não é calculada no código atual; seria uma extensão inferida.
- Em ações com dois participantes, a proposta é usar frame `6` para ambos, com facing voltado um para o outro. Isso é inferência, pois o código atual não trata interação visual.

## 5. Fallback formal proposto

Ordem de fallback:

1. Se `PARTICIPANT_STATE_WALKING` e `dx`/`dy` válidos:
   - usar `36 + ((int)(animation_time * 8) % 4) * 9 + facing`.
2. Senão, se a ação tiver frame estático mapeado:
   - usar esse frame.
   - no conjunto observado, isso equivale a `6`.
3. Senão:
   - usar frame `6`.
4. Se o frame calculado não estiver no conjunto observado:
   - usar frame `6`.
5. Se `facing` não estiver em `{0, 1, 3, 5, 6}`:
   - usar `6`.
6. Se a variante `i % 12` for inválida para `artwork_actor_scaled`:
   - usar variante `0` (inferência).
7. Se a projeção estiver fora da área visível:
   - manter a regra de desenho do ator conforme o código atual;
   - para labels, o código já ignora posicionamentos inválidos.

## 6. Integração sugerida sem gerar imagens

Pseudo-código ilustrativo, marcado como inferência:

```c
static int static_pose_for_action(ParticipantAction action) {
    /* No trecho analisado, o unico frame estatico observado e 6. */
    (void)action;
    return 6;
}

int frame;
if (p->state == PARTICIPANT_STATE_WALKING) {
    if (dx || dy) {
        facing[i] = dy < 0 ? (dx ? 1 : 0)
                   : dy > 0 ? (dx ? 5 : 6)
                   : 3;
        flipped[i] = dx < 0;
    }
    frame = 36 + ((int)(animation_time * 8) % 4) * 9 + facing[i];
} else {
    frame = static_pose_for_action(p->action); /* fallback: 6 */
}
```

Observação: `ParticipantAction` não aparece no trecho fornecido; sua existência é inferência.

## 7. Riscos e limitações

- Frame `6` pode não ser uma pose neutra universal; pode ser uma pose específica do sprite original. Sem os assets, isso é inferência.
- Usar frame de caminhada congelado para ações como academia pode parecer movimento involuntário.
- Ações com props dependem da ordenação por `y`, já existente no render.
- Ações com dois participantes exigem coordenação de facing que o código atual não implementa.
- O render atual não distingue ação; portanto, a proposta exige extensão da lógica de jogo/render.