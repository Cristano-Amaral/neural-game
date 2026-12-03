# Estado — F0

## M0.1 — Aprovada / Concluída
Tentativa 1, 2026-12-03, sessão atual do Codex.
Branch `f0/m0.1-repositorio-cpp-cmake`, base
`2b38c20fd6fb9b51f829d692ce73b4b35e2fb9bd`.
Entrega publicada no commit `f73d5e8`, com upstream em
`origin/f0/m0.1-repositorio-cpp-cmake`. Tentativa 1 aprovada explicitamente
pelo responsável em 2026-12-03, neste chat do Codex.
Console C++17/CMake implementado. Configure Windows x64, compilação, link
Debug e execução com retorno 0 comprovados. Evidências T01–T05 em TESTS.md.
Índice: **Concluída** após aprovação. Este ajuste registra o fechamento.

Somente docs/milestones/ já estava não versionado e foi preservado.
DECISIONS.md e docs/phases/F0.md não existiam. A especificação local M0.1
mais o prompt autorizado orientaram a execução. Overview revisão 1.0 preservado.
Sem bloqueio técnico restante; MSBuild precisou de acesso ampliado ao Registro.
Revisão humana concluída. Fechamento documental autorizado para novo commit
e publicação na mesma branch; quebras Markdown da especificação preservadas
com `<br>` em vez de espaços finais.
M0.3, M0.4 e G0 não executados. Não avançar sem autorização.
Esforço humano e tempo automatizado total não instrumentados.

## M0.2 — Aprovada / Concluída

Tentativa 1, 2026-12-03, executada nesta sessão do Codex.
Branch `f0/m0.2-dependencias-graficas-matematicas`; base
`8aa7e6a5efae5ac1e9388aed6818c521ec4e9d11` (merge da M0.1 concluída).
Somente a especificação M0.2 estava não versionada antes da execução;
conteúdo preservado, substituindo três quebras com espaços por `<br>`.
Entrega em diff local, sem stage, commit ou push.

SDL 3.4.2 estática e GLM 1.0.2 header-only por FetchContent, assets oficiais
com SHA-256 fixos. Configure novo Windows x64, compilação/link Debug,
resolução de SDL_GetNumGPUDrivers, dois testes CTest e regressão do console
passaram. Evidências T01–T05 em TESTS.md; fontes/licenças em BUILD_AND_RUN.md.
Índice M0.2: **Em atualização**. Parecer: pronta para revisão, sem bloqueio
técnico restante. Hardware gráfico e clone limpo/G0 não validados nesta entrega.
Sem antecipar M0.3 ou F1. Aprovação e publicação dependem do responsável.
Tempo automatizado conhecido: configure novo 47,3 s (+ geração 0,7 s);
CTest 0,21 s; esforço humano e tempo total não instrumentados.
