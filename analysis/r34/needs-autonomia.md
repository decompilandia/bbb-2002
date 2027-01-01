# Relatório — `needs.c` (Rodada 34)

## 1. O que já funciona de verdade

- `needs_init` inicializa as quatro necessidades em valores razoáveis.
- `needs_update` aplica decaimento linear por `dt` e faz clamp inferior em `0`.
- `needs_apply_eat`, `needs_apply_sleep`, `needs_apply_hygiene` e `needs_apply_fun` aumentam os valores e fazem clamp superior em `100`.
- Há efeitos colaterais simples: comer ajuda um pouco `fun`; atividade de diversão reduz um pouco `sleep`.
- `needs_get_urgent` identifica a necessidade mais baixa entre fome, sono, higiene e diversão.
- `needs_get_priority` retorna prioridade inversa ao valor atual.
- `needs_has_critical` detecta se alguma necessidade está abaixo de `NEED_CRITICAL`.
- `needs_print` expõe estado e necessidade urgente, útil para teste headless.
- O arquivo não depende de SDL, então pode ser compilado/testado isoladamente (inferência).

## 2. Lacunas concretas rumo a jogável completo

- Este módulo manipula apenas um struct `Needs`; não contém loop para “todos” os participantes, nem array/lista de personagens (inferência).
- Não há autonomia real de ação: não existem estados como “indo comer”, “dormindo” ou “tomando banho”, nem locais da casa (cozinha, quarto, banheiro).
- Não há rota, colisão, horário, agenda, interação com objetos ou animação.
- Não há paredão, votação, eliminação, relações sociais, áudio, save/load nem janela SDL neste arquivo (inferência).
- `needs_update` não valida `dt` negativo nem dt excessivo.
- A recuperação automática ainda não existe; hoje ela depende de chamadas externas aos `needs_apply_*`.
- `fun` não tem autonomia própria; o foco pedido é comer/dormir/banho, então isso pode ser aceitável, mas o jogo completo precisará decidir quem inicia lazer.
- Constantes como `NEED_CRITICAL`, taxas de decaimento e escala de `dt` não estão visíveis neste arquivo, então limiares exatos são inferência.

## 3. Patch exato e pequeno

Substituir `needs_update` por esta versão, que mantém o decaimento e adiciona cuidado próprio quando fome, sono ou higiene ficam críticos, sem depender de ordem do jogador:

```c
void needs_update(Needs *n, float dt)
{
    if (dt < 0.0f) dt = 0.0f;

    /* Apply decay rates scaled by delta time */
    n->hunger -= HUNGER_DECAY * dt;
    n->sleep -= SLEEP_DECAY * dt;
    n->hygiene -= HYGIENE_DECAY * dt;
    n->fun -= FUN_DECAY * dt;

    /* Clamp to valid range */
    if (n->hunger < 0) n->hunger = 0;
    if (n->sleep < 0) n->sleep = 0;
    if (n->hygiene < 0) n->hygiene = 0;
    if (n->fun < 0) n->fun = 0;

    /* Autonomia basica (inferencia): quando um need basico fica critico,
       o proprio personagem inicia recuperacao sem comando do jogador.
       Ainda e apenas recuperacao de estado; movimento/animacao/local
       precisam ser tratados pela camada de jogo. */
    if (n->hunger < NEED_CRITICAL) {
        n->hunger += HUNGER_DECAY * dt * 4.0f;
        if (n->hunger > 100.0f) n->hunger = 100.0f;
        n->fun += HUNGER_DECAY * dt * 0.4f;
        if (n->fun > 100.0f) n->fun = 100.0f;
    }

    if (n->sleep < NEED_CRITICAL) {
        n->sleep += SLEEP_DECAY * dt * 4.0f;
        if (n->sleep > 100.0f) n->sleep = 100.0f;
    }

    if (n->hygiene < NEED_CRITICAL) {
        n->hygiene += HYGIENE_DECAY * dt * 4.0f;
        if (n->hygiene > 100.0f) n->hygiene = 100.0f;
    }
}
```

## 4. Como testar headless

Compile com o comando informado:

```sh
gcc -DBBB_SDL_STUB src/*.c -lm -ldl
```

Depois execute o binário gerado em modo headless, se o projeto expuser essa opção (inferência):

```sh
./a.out --headless --ticks 300
```

Para validar especificamente este módulo, use um programa mínimo que inclua `needs.h`, chame `needs_init`, execute vários `needs_update` com `dt` conhecido e imprima com `needs_print`; confirme que valores decaem, não ficam negativos e que, ao forçar um valor abaixo de `NEED_CRITICAL`, a recuperação automática ocorre. Se o projeto já tiver harness de teste, prefira esse harness em vez de criar entrada temporária.