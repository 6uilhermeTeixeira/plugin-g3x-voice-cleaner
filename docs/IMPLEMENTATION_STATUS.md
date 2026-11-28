# Estado da implementação

**Etapa:** protótipo M1 concluído; M2 em validação.

## Implementado

- STFT de 256 pontos, estimativa adaptativa de ruído, redução por bin e latência fixa de 256 amostras.
- Biblioteca DSP C++20 separada do JUCE, com teste CTest.
- Processor JUCE com parâmetros automatizáveis, estado versionado, suporte mono/estéreo, VST3 e Standalone.
- Editor genérico do JUCE para operar o protótipo e testar integração com host.

## Antes de M3 e beta

- Benchmark com dataset autorizado, controle de artefatos mais robusto e UI própria.
- Validar Windows/MSVC e matriz FL Studio, desempenho, acessibilidade e escuta nivelada.
- Cumprir todos os itens restantes do [checklist](RELEASE_CHECKLIST.md).

A interface genérica é provisória. As imagens em `references/` são materiais de pesquisa; a interface final será original G3X.
