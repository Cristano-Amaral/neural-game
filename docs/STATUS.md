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
G0 não aprovado. Não avançar sem autorização.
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
Entrega M0.3 publicada em `21f3526`; conclusão em `ce4557e`, integrada
pelo merge `aacd8c9` na base da M0.4.

game_core portátil C++17, game_platform SDL concreto com RAII e main como
composição. NEURAL_GAME_BUILD_CLIENT=OFF compila somente o núcleo sem
resolver SDL/GLM ou seus testes; modo padrão preserva versões e presets.
Critérios e comandos em TESTS.md, reprodução em BUILD_AND_RUN.md.
Build isolado, configure/build/link do cliente, execução com retorno 0 e
regressão CTest (2/2) passaram no Windows x64/Debug. Diff revisado sem erros.
Índice M0.3: **Concluída**, conforme fechamento integrado na base da M0.4.
Limite: caminho de erro real de SDL_Init(0) avaliado por inspeção, sem
reprodução determinística neste ambiente. Sem vídeo, janela, GPU ou loop.
M0.4/G0 permanece pendente; não foi executado clone limpo nesta milestone.
Esforço humano e tempo automatizado total não instrumentados.

## M0.4 — Aprovada / Concluída; F0/G0 concluídos com a revisão validada

Tentativa 1, 2026-12-03, nesta sessão do Codex.
Branch `f0/m0.4-build-primeiro-executavel`; base
`aacd8c9d98d9af1ecef034d117846ade5aa82f09`, M0.1–M0.3 Concluídas/integradas.
Somente a especificação M0.4 estava não versionada inicialmente; preservada,
com três quebras Markdown convertidas de espaços finais para `<br>`.
Sem stage, commit, push ou PR nesta execução.

Novo smoke CTest do game_client real exige saída exata, retorno 0 e timeout
de processo 5 s/CTest 10 s. Preservados cliente/núcleo/plataforma, presets,
versões, hashes e verificações SDL GPU/GLM.
Validado clone local inicialmente limpo da base, sem build/cache anterior,
mais sobreposição dos dois arquivos de testes candidatos. Build Debug 0,
CTest 3/3, duas execuções diretas 0 e build isolado do núcleo 0, sem SDL/GLM.
Build/testes não acrescentaram mudanças além dos dois arquivos sobrepostos.
Isso não é validação de commit M0.4 nem árvore final limpa de revisão versionada.

Índice M0.4: **Em atualização**; candidata pronta para revisão.
G0 pendente: publicar uma revisão M0.4, repetir os testes em clone limpo
dessa revisão antes do merge, registrar evidências e obter aprovação de M0.4/G0.
Comandos exatos em BUILD_AND_RUN.md; matriz G0/handoff em phases/F0.md;
saídas, identificação da candidata e limites em TESTS.md.
Tempos conhecidos: configure 51,4 s + geração 0,7 s (inclui downloads/probes),
build Debug 29,99 s; CTest 0,32 s. Downloads sem medição separada; esforço
humano e tempo total não instrumentados. Não iniciar fase posterior.

## F1 em andamento — M1.1 concluída

Tentativa 1 na branch f1/m1.1-janela-inicializacao-grafica, base
cfea7e697f5e06002c2b738816343221a4025dbb. F0 integrada e G0 aprovado
no histórico. Build, CTest, smoke, falha controlada e núcleo isolado
passaram. A janela abriu duas vezes com Direct3D 12 e fechou via Alt+F4
com retorno 0. Em 2026-12-04, o responsável aprovou o T03 após confirmar o fundo azul-petróleo antes e depois de minimizar e restaurar, e saída 0 ao fechar pelo X. Evidências em TESTS.md. Integração à main confirmada em 36187ba.

## F1 / M1.2 — Concluída

Branch f1/m1.2-game-loop-delta-time, base 36187bacc4cb0ec625d8e6a59c57a84757ef82f6.
O responsável aceitou tecnicamente a M1.2 com base nas [evidências T01–T07](TESTS.md#f1--m12--tentativa-1) no Windows x64.
F1 em andamento. Evidências e reprodução em TESTS.md.

## F1 / M1.3 — Concluída

Base c38edd6537b6092cb51765bf9b87677c46b31145, merge da M1.2 na main.
O responsável concedeu o aceite técnico com base nas [evidências T01–T07](TESTS.md#f1--m13--tentativa-1) no Windows x64/Debug com Direct3D 12. A F1 segue em andamento.

## F1 / M1.4 — Concluída

Base a77d726ae7f1a077a365496e2783123791b5e82c. Câmera em perspectiva
de pose fixa, matriz por uniforme e aspect do drawable. Aceite técnico do responsável com base nas [evidências T01–T07](TESTS.md#f1--m14--tentativa-1). A F1 segue em andamento.
