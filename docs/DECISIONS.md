# Decisões técnicas

## ADR-001 — Fundação M0.1
Status: implementada conforme autorização; em validação pelo responsável.
Contexto: console próprio sem dependências externas.
Decisão: CMake >= 3.28, C++17 obrigatório por alvo, extensões desativadas;
`game_client`; presets `windows-x64` (Visual Studio 17 2022, x64) e
`windows-debug` (Debug). Build em `build/windows-x64`.
SDK selecionado pelo ambiente, sem caminhos locais fixados no projeto.
Consequências: core/platform/tests somente com marcadores; SDL/GLM em M0.2,
núcleo isolado em M0.3. Nenhuma dependência ou conteúdo de terceiros incorporado.
Fase/milestone: F0/M0.1, tentativa 1, 2026-12-03.
