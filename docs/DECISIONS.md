# Decisões técnicas

## ADR-001 — Fundação M0.1
Status: aceita pelo responsável no fechamento da M0.1 (tentativa 1).
Contexto: console próprio sem dependências externas.
Decisão: CMake >= 3.28, C++17 obrigatório por alvo, extensões desativadas;
`game_client`; presets `windows-x64` (Visual Studio 17 2022, x64) e
`windows-debug` (Debug). Build em `build/windows-x64`.
SDK selecionado pelo ambiente, sem caminhos locais fixados no projeto.
Consequências: core/platform/tests somente com marcadores; SDL/GLM em M0.2,
núcleo isolado em M0.3. Nenhuma dependência ou conteúdo de terceiros incorporado.
Fase/milestone: F0/M0.1, tentativa 1, 2026-12-03.

## ADR-002 — Releases fixadas de SDL3 e GLM

Status: implementada; em validação pelo responsável.
Fase/milestone: F0/M0.2, tentativa 1, 2026-12-03; base `8aa7e6a`.

Decisão: FetchContent com assets oficiais de SDL 3.4.2 e GLM 1.0.2,
URLs e SHA-256 fixos em `cmake/Dependencies.cmake`. Ambas as releases
constam como não prerelease nas APIs oficiais do GitHub. A escolha fixa
versões estáveis verificadas; não exige acompanhar automaticamente a última.
`FETCHCONTENT_TRY_FIND_PACKAGE_MODE=NEVER` evita pacotes globais.
Fontes, archives, binários e logs permanecem sob `build/`, ignorado no Git.

SDL usa licença zlib (`LICENSE.txt` da release) e ligação estática pelo alvo
`SDL3::SDL3-static`, somente em `sdl_gpu_link_check`. A escolha evita distribuir
uma DLL SDL para esta verificação. GLM oferece MIT ou Happy Bunny;
adota-se MIT (`copying.txt` da release), via alvo header-only `glm::glm`,
somente em `glm_math_test`. Os avisos de licença originais permanecem nas
fontes obtidas; eventual distribuição deverá preservar os avisos aplicáveis.
Versões, fontes, hashes completos e caminhos em BUILD_AND_RUN.md.

Habilita-se C na raiz porque SDL contém fontes C; os alvos próprios continuam
em C++17 por alvo. SDL estática/GPU habilitadas; testes, exemplos e instalação
upstream desabilitados. GLM sem biblioteca compilada, testes ou instalação.
Subsistemas padrão da SDL são compilados sem inicialização pelo projeto.

Verificação SDL: chamada real a `SDL_GetNumGPUDrivers`, declarada no header
oficial `SDL3/SDL_gpu.h`, enumera apenas backends compilados. Mapa MSVC e
símbolo indefinido no objeto demonstram a resolução na biblioteca estática.
Sem `SDL_Init`, janela, contexto ou dispositivo. Não valida hardware/driver.
GLM verifica dot e cross conhecidos, tolerância 1e-5 e rejeição de não finitos.
CTest registra ambos, timeout de 10 s; preset falha se não encontrar testes.
`game_client` permanece sem vínculo SDL/GLM. Não há game_core ou plataforma.
