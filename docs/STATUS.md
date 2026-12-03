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
M0.4 e G0 não executados. Não avançar sem autorização.
Esforço humano e tempo automatizado total não instrumentados.

## M0.2 — Aprovada / Concluída

Tentativa 1, 2026-12-03, executada nesta sessão do Codex.
Branch `f0/m0.2-dependencias-graficas-matematicas`; base
`8aa7e6a5efae5ac1e9388aed6818c521ec4e9d11` (merge da M0.1 concluída).
Somente a especificação M0.2 estava não versionada antes da execução;
conteúdo preservado, substituindo três quebras com espaços por `<br>`.
Entrega da M0.2 publicada em `291a0dc` e integrada pelo merge `21a9d28`,
base da M0.3. Cabeçalho e índice Concluída já presentes nessa base.

SDL 3.4.2 estática e GLM 1.0.2 header-only por FetchContent, assets oficiais
com SHA-256 fixos. Configure novo Windows x64, compilação/link Debug,
resolução de SDL_GetNumGPUDrivers, dois testes CTest e regressão do console
passaram. Evidências T01–T05 em TESTS.md; fontes/licenças em BUILD_AND_RUN.md.
Índice M0.2: **Concluída**, conforme estado integrado verificado na preparação
da M0.3. Hardware gráfico e clone limpo/G0 não foram validados na M0.2.
Tempo automatizado conhecido: configure novo 47,3 s (+ geração 0,7 s);
CTest 0,21 s; esforço humano e tempo total não instrumentados.

## M0.3 — Aprovada / Concluída

Tentativa 1, 2026-12-03, nesta sessão do Codex.
Branch `f0/m0.3-abstracao-minima-plataforma`; base
`21a9d28419b1004407ebd13919c2d47ae5f93632` com M0.2 integrada/Concluída.
Estado inicial: apenas a especificação M0.3 não versionada, preservada;
três quebras Markdown com espaços convertidas para `<br>`.
Entrega em diff local sem stage, commit ou push.

game_core portátil C++17, game_platform SDL concreto com RAII e main como
composição. NEURAL_GAME_BUILD_CLIENT=OFF compila somente o núcleo sem
resolver SDL/GLM ou seus testes; modo padrão preserva versões e presets.
Critérios e comandos em TESTS.md, reprodução em BUILD_AND_RUN.md.
Build isolado, configure/build/link do cliente, execução com retorno 0 e
regressão CTest (2/2) passaram no Windows x64/Debug. Diff revisado sem erros.
Índice M0.3: **Em atualização** até revisão do responsável.
Limite: caminho de erro real de SDL_Init(0) avaliado por inspeção, sem
reprodução determinística neste ambiente. Sem vídeo, janela, GPU ou loop.
M0.4/G0 permanece pendente; não foi executado clone limpo nesta milestone.
Esforço humano e tempo automatizado total não instrumentados.
