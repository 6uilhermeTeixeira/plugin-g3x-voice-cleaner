# Contrato de parâmetros e preparação beta

IDs e valores atuais são os usados pelo estado serializado versão 1. Alterações futuras exigem migração explícita de sessão.

| ID | Nome | Tipo | Faixa ou opções | Padrão |
| --- | --- | --- | --- | --- |
| `reductionDb` | Reduction | Float | 0.000000, 24.000000 | 12.000000 |
| `sensitivity` | Sensitivity | Float | 0.000000, 1.000000 | 0.500000 |
| `artifactControl` | Artifact control | Float | 0.000000, 1.000000 | 0.500000 |
| `noiseProfile` | Noise profile | Choice | Auto, Learn | 0 |
| `monitor` | Monitor | Choice | Clean, Removed | 0 |
| `mix` | Mix | Float | 0.000000, 1.000000 | 1.000000 |
| `outputDb` | Output | Float | -12.000000, 12.000000 | 0.000000 |
| `bypass` | Bypass | Bool | false, true | false |

Presets de fábrica: Default, Light Cleanup, Noisy Room. Cada preset parte dos padrões e altera os controles indicados no código. O índice escolhido é salvo no estado; o host recebe as mudanças de parâmetro.

| Preset | Valores alterados em relação ao padrão |
| --- | --- |
| Light Cleanup | `reductionDb` = 6.000000, `sensitivity` = 0.350000, `artifactControl` = 0.700000 |
| Noisy Room | `reductionDb` = 18.000000, `sensitivity` = 0.700000, `artifactControl` = 0.650000 |

Latência declarada: **256 samples**.

Varredura DSP em Release: 44,1/48/96 kHz, blocos 64/256/1024, mono/estéreo e sinais com silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf e parâmetros finitos fora da faixa. Maior uso medido: **3.61% de um núcleo** nesta VM. A medida cobre apenas o motor DSP, sem custo de host, e deve ser repetida no equipamento de release.

Pico RSS do processo de varredura nesta VM: **4.2 MiB** (inclui runtime e processo).

Resultados completos: [validação de 28/11/2026](validation/2026-11-28/VALIDATION_RESULTS.md).
