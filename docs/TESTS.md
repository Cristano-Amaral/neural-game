# Evidências — F0/M0.1

Tentativa 1, 2026-12-03; branch f0/m0.1-repositorio-cpp-cmake.
Base 2b38c20fd6fb9b51f829d692ce73b4b35e2fb9bd; diff local sem commit.
Ambiente e caminhos em BUILD_AND_RUN.md.

## M0.1-T01 — Ambiente
Executados: `git --version`, `cmake --version`, `Get-Command git,cmake`,
`[System.Runtime.InteropServices.RuntimeInformation]::OSDescription`,
`[System.Runtime.InteropServices.RuntimeInformation]::OSArchitecture` e
`& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -format json`.
Resultado: Windows 10.0.26300 X64, Git 2.46.2.windows.1, CMake 3.31.6-msvc6,
VS 2022 17.14.39. Configure confirmou MSVC 19.44.35228.0 e SDK 10.0.26100.0.
Inventário concluído com código 0.

## M0.1-T02 — Configuração
`cmake --list-presets=all`: 0; windows-x64 e windows-debug disponíveis.
Confirmado por Test-Path que build/windows-x64 não existia inicialmente.
`cmake --preset windows-x64`: 1; MSB4184, acesso ao Registro negado no sandbox.
`cmake --preset windows-x64 --fresh`, com permissão ampliada: 0.
Saída: SDK 10.0.26100.0, MSVC 19.44.35228.0, configuração e geração concluídas.
`Select-String -Path build/windows-x64/CMakeCache.txt -Pattern 'CMAKE_GENERATOR:|CMAKE_GENERATOR_PLATFORM:'`
confirmou Visual Studio 17 2022 e x64.

## M0.1-T03 — Compilação e link
`cmake --build --preset windows-debug`, com permissão ampliada: 0.
MSBuild 17.14.51 compilou main.cpp e ligou
`C:\dev\neural-game\build\windows-x64\client\Debug\game_client.exe`.
Sem avisos/erros reportados no build.
`Select-String -Path build/windows-x64/client/game_client.vcxproj -Pattern 'LanguageStandard|WindowsTargetPlatformVersion|PlatformToolset'`
confirmou stdcpp17, SDK 10.0.26100.0 e toolset v143, inclusive para Debug.

## M0.1-T04 — Execução
Executado diretamente o binário recém-gerado:

```powershell
& .\build\windows-x64\client\Debug\game_client.exe
$runCode = $LASTEXITCODE
Write-Output "EXIT_CODE=$runCode"
exit $runCode
```

Saída: `Neural Game: inicializacao M0.1.` e `EXIT_CODE=0`; processo retornou 0.

## M0.1-T05 — Estrutura e Git
`Get-ChildItem client,tests -Recurse -Force` confirmou CMakeLists, main.cpp e
.gitkeep em client/src/core/, client/src/platform/ e tests/.
`git diff --check`: 0, sem erros; aviso de normalização LF/CRLF no README.
`git check-ignore -v build/windows-x64/CMakeCache.txt .vs/local .vscode/settings.json .idea/workspace.xml CMakeUserPresets.json`: 0.
Todas as cinco entradas foram ignoradas pelas respectivas regras de .gitignore.
`git status --short --branch` conferido antes e depois da implementação.
Documentos, índice e conteúdo dos novos arquivos revisados. Overview, agentes
e especificação preexistente não versionada em docs/milestones/ preservados.
Os marcadores são arquivos novos disponíveis para stage; não foram commitados.

Não havia testes de código anteriores. tests/ contém somente marcador;
o smoke test direto é a validação funcional da milestone.
Clone limpo e gate integrado G0 permanecem pendentes para M0.4.

# Evidências — F0/M0.2

Tentativa 1, 2026-12-03; branch `f0/m0.2-dependencias-graficas-matematicas`.
Base `8aa7e6a5efae5ac1e9388aed6818c521ec4e9d11`, merge da M0.1 concluída.
Estado inicial: somente `docs/milestones/F0/M0.2_Especificacao.md` não versionado.
Sem alteração de agentes ou overview. Trabalho em diff local sem commit.
Ambiente: Windows 10.0.26300 X64; CMake 3.31.6-msvc6, MSVC C/C++
19.44.35228.0 Hostx64/x64, VS 2022, MSBuild 17.14.51, SDK 10.0.26100.0.
Configure e build usaram permissão ampliada para toolchain/rede.

## M0.2-T01 — Obtenção e configure novo — Passou

```powershell
if (Test-Path build/m0.2-windows-x64) { throw 'Diretorio de validacao deve ser novo' }
cmake --list-presets=all
cmake --preset windows-x64 -B build/m0.2-windows-x64 -DFETCHCONTENT_QUIET=OFF
```

Diretório inicialmente ausente. Listagem de presets e configure: código 0.
Listou configure windows-x64, build windows-debug e test windows-debug.
Saída de FetchContent registrou download dos URLs fixados e `verifying file...`
para SDL3-3.4.2.tar.gz e glm-1.0.2.zip, seguido de extração e configure concluído.
Get-FileHash -Algorithm SHA256 nos dois archives em `_deps/*-subbuild/*-populate-prefix/src/`
confirmou os mesmos hashes publicados e fixados (completos em BUILD_AND_RUN.md).
SDL: `SDL-release-3.4.2-0-g683181b47`; GLM: `Version 1.0.2`.
Cache confirmou Visual Studio 17 2022, x64, SDL_SHARED=OFF, SDL_STATIC=ON,
SDL_GPU=ON, GLM_BUILD_LIBRARY=OFF; FETCHCONTENT_SOURCE_DIR_SDL3 e _GLM vazios.
Includes/projetos apontam para `_deps`, sem find_package global (modo NEVER).
PkgConfig e LibUSB opcionais não encontrados; sem impedir configure/build.
Configure: 47,3 s, geração 0,7 s. Log local: `build/m0.2-evidence/configure.log`.

## M0.2-T02 — Compilação e ligação SDL GPU — Passou

```powershell
cmake --build build/m0.2-windows-x64 --config Debug --target sdl_gpu_link_check glm_math_test game_client --parallel 4
```

Código 0. SDL_gpu.c, SDL_gpu_d3d12.c e SDL_gpu_vulkan.c foram compilados;
produzida `_deps/sdl3-build/Debug/SDL3-static.lib`, seguida de
`tests/Debug/sdl_gpu_link_check.exe`. Código próprio com C++17 por alvo.
Fonte inclui `SDL3/SDL_gpu.h` e chama `SDL_GetNumGPUDrivers`; nenhum SDL_Init,
janela ou dispositivo. Alvo vinculado: SDL3::SDL3-static, vínculo PRIVATE.

```powershell
Select-String -Path build/m0.2-windows-x64/tests/Debug/sdl_gpu_link_check.map -Pattern 'SDL_GetNumGPUDrivers'
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\bin\Hostx64\x64\dumpbin.exe' /symbols build/m0.2-windows-x64/tests/sdl_gpu_link_check.dir/Debug/sdl_gpu_link_check.obj | Select-String SDL_GetNumGPUDrivers
```

Objeto: `UNDEF External | SDL_GetNumGPUDrivers`, comprovando referência externa.
Mapa: `SDL_GetNumGPUDrivers ... SDL3-static:SDL_dynapi.obj` e
`SDL_GetNumGPUDrivers_REAL ... SDL3-static:SDL_gpu.obj`.
Símbolo resolvido na SDL estática, inclusive implementação por trás da dynapi.
Log local de compilação/link: `build/m0.2-evidence/build.log`.

## M0.2-T03 — CTest e GLM — Passou

```powershell
ctest --test-dir build/m0.2-windows-x64 -C Debug --output-on-failure --no-tests=error -V
```

Código 0; `100% tests passed, 0 tests failed out of 2`, total 0,21 s.
- sdl_gpu_link_check: Passed; `SDL_GetNumGPUDrivers linked; compiled-in backends: 2`.
- glm_math_test: Passed; `GLM: dot=32; cross=(-3,6,-3)`.

GLM usa a=(1,2,3), b=(4,5,6). Dot esperado 32 e cross esperado (-3,6,-3),
tolerância 1e-5; divergência ou valor não finito retorna 1. Sem framework externo.
CTest tem timeout de 10 s por teste. Não havia outros testes anteriores além
do smoke test do console. Log local: `build/m0.2-evidence/ctest.log`.

## M0.2-T04 — Regressão do console — Passou

O build T02 recompilou main.cpp e ligou game_client no diretório novo.

```powershell
& .\build\m0.2-windows-x64\client\Debug\game_client.exe
$clientExit = $LASTEXITCODE
Write-Output "GAME_CLIENT_EXIT=$clientExit"
```

Saída: `Neural Game: inicializacao M0.1.` e `GAME_CLIENT_EXIT=0`.
client/CMakeLists.txt e main.cpp preservados, sem vínculo SDL ou GLM.

## M0.2-T05 — Diff, documentos e ignore — Passou

`git diff --check`: código 0, sem erros. `git status --short --branch`
confirmou branch correta, arquivos somente da milestone e nenhum artefato gerado.
Conteúdo dos novos arquivos, diff e documentos revisados; índice preserva M0.1
Concluída e registra M0.2 Em atualização com link à especificação.
Status M0.2 Em validação. Não houve stage, commit ou push.
Marcador tests/.gitkeep removido porque a pasta passou a conter código.
Três quebras Markdown na nova especificação foram preservadas com `<br>`
para evitar os mesmos avisos de whitespace da M0.1.

```powershell
git check-ignore -v build/m0.2-windows-x64/CMakeCache.txt build/m0.2-windows-x64/_deps/sdl3-src/LICENSE.txt build/m0.2-windows-x64/_deps/glm-src/copying.txt build/m0.2-evidence/configure.log
```

Código 0; todos cobertos por `.gitignore:38:build/`. Nenhuma alteração
necessária nas regras existentes. Downloads preliminares para inspeção de
licenças ficaram em build/m0.2-sources; não substituíram os downloads T01.

## Limites e parecer M0.2

Pronta para revisão, sem bloqueio técnico. A evidência SDL cobre compilação,
ligação e enumeração dos backends compilados; não valida driver, hardware,
contexto, dispositivo ou renderização. Sem game_core ou plataforma implementada.
Clone limpo/G0 permanece M0.4; aprovação da M0.2 pertence ao responsável.
Comandos usuais por presets e alternativa de rede restrita em BUILD_AND_RUN.md.
Esforço humano e tempo total não instrumentados; tempos conhecidos acima.

# Evidências — F0/M0.3

Tentativa 1, 2026-12-03, sessão atual do Codex.
Branch `f0/m0.3-abstracao-minima-plataforma`.
Base `21a9d28419b1004407ebd13919c2d47ae5f93632`, merge da M0.2.
`git merge-base --is-ancestor 291a0dc HEAD`: 0; M0.2 integrada e Concluída
no índice. Apenas a especificação M0.3 estava não versionada inicialmente.
Trechos antigos de M0.2 ainda em validação foram alinhados ao estado integrado.
Ambiente: Windows 10.0.26300 X64, Git 2.46.2.windows.1, CMake 3.31.6-msvc6,
MSVC C/C++ 19.44.35228.0 (Hostx64/x64), SDK 10.0.26100.0, VS 2022,
MSBuild 17.14.51. Comandos de toolchain/rede usaram permissão ampliada.

## M0.3-T01 — Build isolado sem dependências — Passou

```powershell
if (Test-Path build/m0.3-core-only) { throw 'Build isolado deve ser novo' }
cmake --preset windows-x64 -B build/m0.3-core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/m0.3-core-only --config Debug --target game_core
```

Configure e build: código 0. CMake detectou somente compilador C++; configure
6,5 s e geração 0,1 s. Compilou startup.cpp e produziu
`build/m0.3-core-only/client/src/core/Debug/game_core.lib`.
Verificações adicionais: Test-Path de `_deps` retornou falso;
Select-String no CMakeCache.txt por `FETCHCONTENT|SDL3|GLM|CMAKE_C_COMPILER:`
não encontrou entradas. Saídas: `CORE_ONLY_NO_DEPS=OK` e
`CORE_CACHE_NO_FETCHCONTENT_SDL_GLM_C=OK`.
Não houve obtenção/resolução SDL/GLM nem uso de cache de dependências prévio.
A pasta de build era nova; o CMake não incluiu Dependencies.cmake.
Projetos gerados contêm game_core e utilitários CMake/CTest, sem cliente,
plataforma ou testes SDL/GLM. CTest habilitado não causa resolução de bibliotecas.
Logs: `build/m0.3-evidence/core-configure.log` e `core-build.log`.

## M0.3-T02 — Direção dos vínculos e headers — Passou por inspeção

Comando: `rg -n '^#include|target_link_libraries|target_include_directories|add_library' client`.
Núcleo: startup.hpp inclui somente string_view, startup.cpp somente startup.hpp;
CMake de game_core não tem target_link_libraries. Não há SDL, GLM, rede ou SO
no núcleo. stdcpp17 e include somente client/src/core confirmados nos projetos
game_core.vcxproj dos builds isolado e padrão por Select-String.
Fronteira pública da plataforma inclui somente string_view, retorna bool e
string_view e não contém tipos SDL. Includes SDL estão em sdl_platform.cpp.
main inclui somente startup.hpp, sdl_platform.hpp e iostream.

Vínculos CMake:
- game_client PRIVATE game_core game_platform.
- game_platform PRIVATE SDL3::SDL3-static.
- game_core sem vínculo com plataforma ou dependências externas.

Projetos gerados confirmam includes do cliente somente core/platform;
includes SDL aparecem apenas em game_platform (e no teste SDL já existente).
Link final do cliente lista game_core.lib, game_platform.lib e SDL3-static.lib
pela dependência estática transitiva, sem transferir includes SDL ao main.
Presets e cmake/Dependencies.cmake sem alterações: versões e hashes preservados.

## M0.3-T03 — Cliente padrão e ciclo de vida — Passou; erro por inspeção

```powershell
if (Test-Path build/m0.3-windows-x64) { throw 'Build padrao deve ser novo' }
cmake --preset windows-x64 -B build/m0.3-windows-x64 -DFETCHCONTENT_QUIET=OFF
cmake --build build/m0.3-windows-x64 --config Debug --target game_client sdl_gpu_link_check glm_math_test --parallel 4
& .\build\m0.3-windows-x64\client\Debug\game_client.exe
$clientCode = $LASTEXITCODE
Write-Output "GAME_CLIENT_EXIT=$clientCode"
```

Configure, build/link e execução: código 0 em cada etapa.
Configure padrão: 46,2 s, geração 0,7 s; novos downloads FetchContent com
validação de hash e releases SDL 3.4.2/GLM 1.0.2. PkgConfig e LibUSB opcionais
não encontrados, sem impedir o build. Produzidos game_core.lib,
game_platform.lib e client/Debug/game_client.exe, além das verificações.
Saída real: `Neural Game: inicializacao M0.1.` e `GAME_CLIENT_EXIT=0`.
Sem avisos/erros reportados na compilação/link.

Inspeção de main e sdl_platform.cpp: proprietário criado na thread principal,
SDL_SetMainReady seguido de SDL_Init(0), nenhum subsistema de vídeo;
SDL_Quit no destrutor tanto no sucesso quanto no retorno antecipado de erro.
Se SDL_Init retornar false, initialized() é false; erro SDL é consumido antes
da limpeza e main retorna 1 com `Neural Game: falha em SDL_Init(0): ...` em stderr.
O contrato de SDL_Quit no SDL_init.h da release autoriza chamada após erro
na inicialização. SDL_MAIN_HANDLED permanece privado ao .cpp.

Não foi identificada uma forma determinística aplicável de falhar SDL_Init(0)
neste ambiente sem injeção artificial ou ativar subsistemas fora do escopo.
O caminho de erro foi somente inspecionado, não executado; não há alegação de
falha real reproduzida. Nenhuma opção artificial de falha foi adicionada ao cliente.
Referências oficiais: https://wiki.libsdl.org/SDL3/SDL_Init e
https://wiki.libsdl.org/SDL3/SDL_SetMainReady; contrato SDL_Quit conferido também
no header local da release 3.4.2. Sem validação de vídeo/driver/dispositivo.
Logs: `build/m0.3-evidence/client-configure.log` e `client-build.log`.

## M0.3-T04 — Regressão CTest Debug — Passou

```powershell
ctest --test-dir build/m0.3-windows-x64 -C Debug --output-on-failure --no-tests=error -V
```

Código 0; `100% tests passed, 0 tests failed out of 2`, tempo 0,18 s.
- sdl_gpu_link_check: Passed (0,06 s); backends compilados: 2.
- glm_math_test: Passed (0,04 s); dot=32, cross=(-3,6,-3).

Testes encontrados e executados; nenhum caso de zero testes foi contado
como aprovação. Fontes/registro dos testes da M0.2 preservados.
Log: `build/m0.3-evidence/ctest.log`.

## M0.3-T05 — Diff e documentação — Passou

`git diff --check`: 0. `git status --short --branch`: branch correta, somente
alterações da milestone e especificação nova, sem artefatos no diff.
Conteúdo dos arquivos novos, includes, vínculos e documentos revisados.
Marcadores .gitkeep removidos somente de core/platform, agora com conteúdo.
Especificação preexistente preservada, com três quebras de Markdown convertidas
para `<br>` em vez de espaços finais. Overview e arquivos dos agentes preservados.
Índice: M0.1/M0.2 Concluídas; M0.3 Em atualização com link à especificação.
STATUS e plano F0 registram M0.3 Em validação; sem commit ou push.

```powershell
git check-ignore -v build/m0.3-core-only/client/src/core/Debug/game_core.lib build/m0.3-windows-x64/_deps/sdl3-src/LICENSE.txt build/m0.3-evidence/client-build.log
```

Código 0; três caminhos cobertos por `.gitignore:38:build/`.
Sem mudança em .gitignore, CMakePresets.json ou cmake/Dependencies.cmake.

## Parecer M0.3 e próximo gate

Pronta para revisão, Em validação. Limite conhecido: caminho de falha de
inicialização inspecionado, sem falha real induzida. Build/execução Windows x64
comprovados nos modos pertinentes, sem alegar aprovação do responsável.
Clone limpo/G0 permanece na M0.4; janela, GPU em execução, shaders, renderização,
loop, câmera, rede e servidor não implementados. Tempo humano e total não
instrumentados; tempos conhecidos registrados acima.
PR previsto: base main, origem f0/m0.3-abstracao-minima-plataforma.
Objetivo: isolar núcleo portátil e ciclo de vida SDL. Mudanças: game_core,
game_platform RAII, composição em main, modo sem cliente/dependências,
documentação e regressões T01–T05 acima. Nenhum PR/publicação feito nesta execução.

# Evidências — F0/M0.4

Tentativa 1, 2026-12-03; sessão atual do Codex.
Branch `f0/m0.4-build-primeiro-executavel`.
Base `aacd8c9d98d9af1ecef034d117846ade5aa82f09`.
M0.1–M0.3 Concluídas e integradas: merge-base --is-ancestor com f73d5e8,
291a0dc e ce4557e retornou 0 em cada caso. Apenas a especificação M0.4
estava não versionada antes desta execução, preservada com quebras `<br>`.
Sem stage, commit, push ou PR. G0 não aprovado; F0 não concluída.

## Revisão efetivamente testada

Não há commit M0.4 testado. Foi validada a base acima mais dois arquivos
candidatos, copiados do checkout da implementação para um clone novo local:

```powershell
git clone --no-local --single-branch --branch f0/m0.4-build-primeiro-executavel C:/dev/neural-game C:/dev/neural-game/build/m0.4-candidate
Copy-Item tests/CMakeLists.txt build/m0.4-candidate/tests/CMakeLists.txt
Copy-Item tests/game_client_smoke.cmake build/m0.4-candidate/tests/game_client_smoke.cmake
```

Clone retornou 0, HEAD aacd8c9d98d9af1ecef034d117846ade5aa82f09;
`git status --porcelain` inicialmente vazio e build/ ausente.
A opção --no-local obtém objetos Git sem copiar diretórios gerados do checkout.
Somente os dois arquivos acima foram sobrepostos; documentação revisada no
checkout principal. SHA-256 bruto das cópias idêntico antes/depois dos testes:

| Arquivo candidato | SHA-256 observado |
|---|---|
| tests/CMakeLists.txt | `517d01e2eecacf2143549c5a64c2e5d4914e81e5b22ec422e505ccf14b9b24ce` |
| tests/game_client_smoke.cmake | `83d1828024f7aac69375ff5528eed9951bbf040ae61929831e6ec86436b40d25` |

Isso identifica a candidata sem apresentá-la como validação de commit.

## Ambiente M0.4

**REGISTRATADA A APROVAÇÃO DA M0.4 e do G0**

Windows 10.0.26300 X64, Git 2.46.2.windows.1, CMake 3.31.6-msvc6,
VS Community 2022 instalação 17.14.37614.0, MSBuild 17.14.51,
MSVC C/C++ 19.44.35228.0 Hostx64/x64, Windows SDK 10.0.26100.0.
Versões reconfirmadas por comandos de inventário e configure; caminhos
completos em BUILD_AND_RUN.md. Gerador Visual Studio 17 2022, x64, Debug.
Harness exigiu permissão ampliada para toolchain/rede. Nenhum componente
instalado, nenhum IDE ou serviço do jogo iniciado para executar o cliente.

## M0.4-T01 — Configure em clone novo — Passou na candidata; G0 pendente

Da raiz C:/dev/neural-game, após o clone e as cópias acima:

```powershell
cmake --preset windows-x64 -S build/m0.4-candidate -B build/m0.4-candidate/build/windows-x64 -DFETCHCONTENT_QUIET=OFF
```

Código 0. Sem build/cache no clone antes do configure; nenhum override
FETCHCONTENT_SOURCE_DIR. FetchContent baixou os assets fixados, registrou
`verifying file...` e extração. Get-FileHash -Algorithm SHA256 nos arquivos
obtidos em `_deps/*-subbuild/*-populate-prefix/src/` confirmou:
- SDL3-3.4.2.tar.gz: ef39a2e3f9a8a78296c40da701967dd1b0d0d6e267e483863ce70f8a03b4050c.
- glm-1.0.2.zip: 77fff075c5ab0caf076fade41558c5458d9a242aba2b2076bb72008bdb51a35e.

Sem instalação global SDL/GLM. SDL estática; GPU compilada; GLM header-only.
PkgConfig/LibUSB opcionais não encontrados; não impediram o configure/build.
Configure 51,4 s + geração 0,7 s, incluindo downloads/probes; tempo de download
não medido separadamente. Log: `build/m0.4-evidence/configure.log`.
Falta repetir sobre commit M0.4 publicado, sem sobreposição local.

## M0.4-T02 — Build Debug e três testes CTest — Passou na candidata

Com diretório de trabalho `C:/dev/neural-game/build/m0.4-candidate`:

```powershell
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --no-tests=error -V
```

Build/compilação/link: código 0, 29,986 s medidos por Stopwatch.
Produzidos game_core.lib, SDL3-static.lib, game_platform.lib, game_client.exe
mais executáveis de verificações SDL/GLM; sem avisos/erros reportados no build.
Binário real: `C:\dev\neural-game\build\m0.4-candidate\build\windows-x64\client\Debug\game_client.exe`.
CTest: código 0, `100% tests passed, 0 tests failed out of 3`, total 0,32 s.
- sdl_gpu_link_check: Passed, 0,09 s; backends compilados: 2.
- glm_math_test: Passed, 0,05 s; dot=32, cross=(-3,6,-3).
- game_client_smoke: Passed, 0,11 s; saída exata, retorno 0, término em até 5 s.

CTest lista caminho do game_client Debug via TARGET_FILE; script CMake
verifica RESULT_VARIABLE exatamente 0 e stdout com normalização CRLF/LF.
Timeout interno execute_process 5 s, timeout CTest explícito 10 s.
Logs: `build/m0.4-evidence/build.log` e `ctest.log`.

Controles negativos adicionais (sem alterar produto), no mesmo clone:

```powershell
cmake -DCLIENT_EXECUTABLE=C:/Windows/System32/where.exe -P tests/game_client_smoke.cmake
$cmakeExePath = (Get-Command cmake).Source
cmake "-DCLIENT_EXECUTABLE=$cmakeExePath" -P tests/game_client_smoke.cmake
```

Ambos retornaram 1, como esperado: primeiro detectou processo com retorno 2;
segundo rejeitou stdout de uso do CMake. Confirma rejeição de retorno não zero
e de saída incorreta. O controle de timeout foi inspecionado, sem execução
artificial de travamento; o cliente real completou dentro do limite.

## M0.4-T03 — Duas execuções diretas — Passou na candidata

No PowerShell, no clone candidato, comando do loop efetivamente executado:

```powershell
1..2 | ForEach-Object {
    $clientOutput = & .\build\windows-x64\client\Debug\game_client.exe
    $clientResult = $LASTEXITCODE
    Write-Output "DIRECT_RUN=$_ OUTPUT=$clientOutput EXIT=$clientResult"
    if ($clientResult -ne 0 -or $clientOutput -ne 'Neural Game: inicializacao M0.1.') {
        throw 'Regressao na execucao direta'
    }
}
```

Saídas reais:
`DIRECT_RUN=1 OUTPUT=Neural Game: inicializacao M0.1. EXIT=0`
`DIRECT_RUN=2 OUTPUT=Neural Game: inicializacao M0.1. EXIT=0`.
Processos independentes invocados pelo PowerShell, sem IDE ou serviço de jogo.
Depende das bibliotecas de runtime Debug instaladas com a toolchain, não de
uma instância do Visual Studio em execução. Não é pacote de distribuição Release.

## M0.4-T04 — Núcleo isolado novo — Passou na candidata

No mesmo clone, build/core-only estava ausente; estes comandos foram executados
após configure padrão e antes da compilação completa:

```powershell
cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/core-only --config Debug --target game_core
```

Configure e build: código 0. Configure 2,5 s, geração 0,1 s.
Produziu `build/core-only/client/src/core/Debug/game_core.lib`.
Test-Path build/core-only/_deps retornou falso. Select-String no cache por
`FETCHCONTENT|SDL3|GLM|CMAKE_C_COMPILER:` não encontrou entradas.
Saída: `CORE_ISOLADO_SEM_DEPENDENCIAS=OK`. Não resolveu SDL/GLM, mesmo com
build completo presente em outro diretório: núcleo não usa seu cache.
Inspeção de CMake/includes preservados: game_core sem target_link_libraries,
header somente string_view, implementação somente seu header; cliente aponta
para núcleo e plataforma, SDL privada na plataforma. Sem SDL, GLM, GPU, rede
ou APIs de SO no núcleo. Modo isolado não registra testes dependentes.
Logs: `build/m0.4-evidence/core-configure.log` e `core-build.log`.

## M0.4-T05 — Estado do clone e revisão — Parcial para G0

Após build/testes, status do clone igual ao estado logo após sobreposição:
` M tests/CMakeLists.txt` e `?? tests/game_client_smoke.cmake`.
Hashes dos dois arquivos idênticos aos de antes; nenhum outro arquivo
alterado ou não versionado apareceu. `git diff --check` no clone: 0.
Portanto builds/testes não sujaram adicionalmente a árvore, mas ela contém
as mudanças candidatas: não é uma árvore limpa da revisão M0.4 versionada.
A confirmação estrita do G0 continua pendente após commit/push e antes do merge.

Checkout principal: diff e arquivos novos revisados; `git diff --check`: 0;
status confirma branch correta, somente arquivos da milestone. Downloads,
binários, clone candidato e logs ficam em build/, ignorado. Preservados overview,
agentes, código do produto, presets e dependências fixadas. Índice M0.4
Em atualização; STATUS Em validação; handoff provisório em phases/F0.md.
Especificação nova incluída no roteiro Git, sem alterar requisitos; suas
três quebras intencionais foram convertidas para `<br>` sem espaços finais.

## G0 e parecer

Candidata pronta para revisão, Em validação. G0/F0 não concluídos.
M0.1–M0.3 Concluídas na base; M0.4 aguarda aprovação. Build, link, três testes,
duas execuções e independência do núcleo comprovados na candidata identificada.
Faltam revisão versionada publicada com M0.4, clone limpo dela sem sobreposição,
repetição dos comandos e registro do SHA/árvore limpa antes do merge, mais
aprovação M0.4/G0. Procedimento exato em BUILD_AND_RUN.md, seção M0.4.
Matriz por critério e handoff provisório em phases/F0.md. Não houve publicação,
merge, avanço de fase, janela ou GPU em execução. Falha real de SDL_Init(0)
permanece limitação de inspeção herdada da M0.3.
Estimativa M0.4: 30 min; realizado humano/total não instrumentado. Tempos
conhecidos acima; espera de download não medida separadamente do configure.

# Complemento M0.4 — Confirmação da revisão publicada em clone limpo

Validação adicional autorizada pelo responsável em 2026-12-03, na mesma
branch `f0/m0.4-build-primeiro-executavel` e sessão do Codex. Não é nova
milestone nem mudança de código. Este registro complementa a tentativa 1
e supre a confirmação versionada que estava pendente no relatório anterior.
M0.4, G0 e F0 continuam aguardando revisão/aprovação; não foram concluídos.

## Revisão, origem e estado inicial

SHA validado: `6c9b557f3dad2b09530e07bf22035c50f04a1f38`.
`git rev-parse HEAD` no checkout de implementação e
`git ls-remote --heads origin f0/m0.4-build-primeiro-executavel` retornaram
esse mesmo SHA, confirmando igualdade com a ponta publicada antes do clone.
Checkout de implementação inicialmente limpo, na branch autorizada com upstream.

Clone remoto novo: `C:\dev\neural-game\build\g0-versioned-6c9b557f`.
O destino não existia; clone retornou 0. Checkout detached do SHA exato: 0.
HEAD confirmado no SHA acima; `git status --porcelain` vazio, código 0;
`git status --short --branch` mostrou somente `## HEAD (no branch)`.
Diretório build/ ausente antes de configurar: sem build ou cache anterior.
Nenhum arquivo foi copiado, sobreposto ou editado no clone: todas as fontes,
presets e scripts de teste usados são os versionados nessa revisão.

Comandos executados no checkout de implementação (com verificações de erro):

```powershell
$revisionToValidate = (git rev-parse HEAD).Trim()
$remoteLine = git ls-remote --heads origin f0/m0.4-build-primeiro-executavel
if ($LASTEXITCODE -ne 0 -or (($remoteLine -split '\s+')[0] -ne $revisionToValidate)) {
    throw 'SHA local diverge da ponta publicada'
}
$validationDir = Join-Path $PWD ('build/g0-versioned-' + $revisionToValidate.Substring(0,8))
if (Test-Path $validationDir) { throw 'Destino ja existe' }
git clone --single-branch --branch f0/m0.4-build-primeiro-executavel https://github.com/Cristano-Amaral/neural-game.git $validationDir
git -C $validationDir checkout --detach $revisionToValidate
git -C $validationDir rev-parse HEAD
git -C $validationDir status --short --branch
if (git -C $validationDir status --porcelain) { throw 'Clone nao limpo' }
if (Test-Path (Join-Path $validationDir 'build')) { throw 'Build/cache anterior presente' }
cmake --preset windows-x64 -DFETCHCONTENT_QUIET=OFF -S $validationDir -B (Join-Path $validationDir 'build/windows-x64')
```

O -S/-B explicita o clone e o mesmo binaryDir do preset padrão. As demais
etapas abaixo usaram o clone como diretório de trabalho. Logs foram gravados
fora dele em `C:\dev\neural-game\build\m0.4-versioned-evidence\`, ignorado no
checkout principal, via Tee-Object. Não houve alteração do clone por logs externos.

## Ambiente observado

Windows 10.0.26300 X64, Git 2.46.2.windows.1, CMake 3.31.6-msvc6,
Visual Studio Community 2022 instalação 17.14.37614.0, MSBuild 17.14.51,
MSVC C/C++ 19.44.35228.0 Hostx64/x64, Windows SDK 10.0.26100.0.
Gerador Visual Studio 17 2022, plataforma x64, configuração Debug.
Caminho CMake: `C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`.
Compilador: `C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\bin\Hostx64\x64\cl.exe`.
Inventário por cmake --version, git --version, RuntimeInformation e vswhere;
toolchain/SDK também confirmados pelo configure. Uso de permissão ampliada
para toolchain/rede no harness; sem instalar componentes ou iniciar IDE/serviço de jogo.

## M0.4-T01 — Configure versionado — Passou

Configure padrão do clone: código 0, `Configuring done (49.8s)` e
`Generating done (0.8s)`. Novos downloads oficiais e validação SHA-256
registrados por FetchContent, sem override de fontes ou pacotes globais.
Get-FileHash nos archives baixados confirmou:
- SDL3-3.4.2.tar.gz: `ef39a2e3f9a8a78296c40da701967dd1b0d0d6e267e483863ce70f8a03b4050c`.
- glm-1.0.2.zip: `77fff075c5ab0caf076fade41558c5458d9a242aba2b2076bb72008bdb51a35e`.

Cache: SDL_SHARED=OFF, SDL_STATIC=ON, GLM_BUILD_LIBRARY=OFF,
FETCHCONTENT_SOURCE_DIR_SDL3/GLM vazios, gerador/plataforma conforme acima.
SDL revisão SDL-release-3.4.2-0-g683181b47 e GLM 1.0.2 na saída.
PkgConfig e LibUSB opcionais não encontrados, sem impedir configure/build.
Log externo: `build/m0.4-versioned-evidence/configure.log`.

## M0.4-T02 — Build/link e CTest versionados — Passou

Com o clone como diretório de trabalho:

```powershell
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --no-tests=error -V
$testInventory = ctest --preset windows-debug --show-only=json-v1 | ConvertFrom-Json
$testNames = @($testInventory.tests.name)
foreach ($expectedTest in @('game_client_smoke','sdl_gpu_link_check','glm_math_test')) {
    if ($expectedTest -notin $testNames) { throw "Teste ausente: $expectedTest" }
}
if ($testNames.Count -ne 3) { throw 'Numero inesperado de testes' }
```

Build: retorno 0, 27,395 s medidos; compilação e ligação concluídas, sem
avisos/erros reportados. Produziu bibliotecas e executáveis nos caminhos
versionados do preset, incluindo o binário real:
`C:\dev\neural-game\build\g0-versioned-6c9b557f\build\windows-x64\client\Debug\game_client.exe`.
CTest: retorno 0, `100% tests passed, 0 tests failed out of 3`, total 0,31 s.
Inventário JSON de testes: retorno 0, nomes e quantidade conferidos;
saída de verificação `DESCOBERTA_TRES_TESTES=OK`.

| Teste descoberto | Resultado | Saída / tempo |
|---|---|---|
| sdl_gpu_link_check | Passed | SDL_GetNumGPUDrivers linked; compiled-in backends: 2 / 0,09 s |
| glm_math_test | Passed | GLM: dot=32; cross=(-3,6,-3) / 0,06 s |
| game_client_smoke | Passed | expected output, exit 0, completed within 5 seconds / 0,09 s |

Smoke invocou o game_client.exe Debug real desse clone, timeout CTest 10 s.
Logs externos: `build/m0.4-versioned-evidence/build.log` e `ctest.log`.

## M0.4-T03 — Duas execuções, mensagem e retorno separados — Passou

No PowerShell, no clone, comando efetivamente usado:

```powershell
1..2 | ForEach-Object {
    $runOutput = @(& .\build\windows-x64\client\Debug\game_client.exe)
    $runExit = $LASTEXITCODE
    $messageExact = $runOutput.Count -eq 1 -and $runOutput[0] -ceq 'Neural Game: inicializacao M0.1.'
    Write-Output "RUN=$_ OUTPUT=[$($runOutput -join '|')] MESSAGE_EXACT=$messageExact EXIT=$runExit"
    if (-not $messageExact) { throw 'Mensagem divergente' }
    if ($runExit -ne 0) { throw 'Codigo diferente de zero' }
}
```

Saídas reais:
`RUN=1 OUTPUT=[Neural Game: inicializacao M0.1.] MESSAGE_EXACT=True EXIT=0`
`RUN=2 OUTPUT=[Neural Game: inicializacao M0.1.] MESSAGE_EXACT=True EXIT=0`.
Mensagem exata (incluindo maiúsculas) verificada independentemente do código
em cada processo; ambas as verificações passaram. Execução direta, sem IDE
ou serviço de jogo. Runtime Debug depende da toolchain instalada, não de IDE aberto.

## M0.4-T04 — Núcleo isolado novo — Passou

No clone, build/core-only não existia antes destes comandos:

```powershell
cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/core-only --config Debug --target game_core
if (Test-Path build/core-only/_deps) { throw 'Dependencias no build isolado' }
if (Select-String build/core-only/CMakeCache.txt -Pattern 'FETCHCONTENT|SDL3|GLM|CMAKE_C_COMPILER:') {
    throw 'Cache isolado inesperado'
}
```

Configure e build: retorno 0; configure 4,3 s, geração 0,1 s.
Produziu `build/core-only/client/src/core/Debug/game_core.lib`.
`_deps` ausente e nenhum match no cache: saída `CORE_SEM_SDL_GLM=OK`.
Sem resolver/baixar SDL/GLM e sem compilador C habilitado no modo isolado.
Inspeção de fontes versionadas: game_core sem target_link_libraries;
startup.hpp inclui só string_view; startup.cpp inclui só startup.hpp.
Projeto gerado confirma stdcpp17 e include apenas no diretório do núcleo,
sem vínculos/headers da plataforma, SDL, GLM, GPU, rede ou SO.
Logs externos: `build/m0.4-versioned-evidence/core-configure.log` e `core-build.log`.

## M0.4-T05 — Estado final do clone e diff documental — Passou

Após todos os testes, `git rev-parse HEAD` ainda retornou
`6c9b557f3dad2b09530e07bf22035c50f04a1f38`.
`git status --short --branch`: somente `## HEAD (no branch)`.
`git status --porcelain`: vazio, retorno 0. `git diff --check`: 0.
Saída da verificação: `CLONE_FINAL_LIMPO=OK`.
Assim, a árvore esteve limpa antes do configure e continuou limpa ao final,
com fontes exclusivamente versionadas. Build/downloads permaneceram ignorados.

No checkout da implementação, somente docs/TESTS.md foi alterado para este
complemento; diff documental revisado e git diff --check executado sem erros.
Índice, STATUS, handoff e demais arquivos não foram alterados ou marcados
como concluídos. Nenhum stage, commit, push ou merge foi executado.

## Parecer da confirmação versionada

A pendência técnica de confirmação do commit publicado em clone limpo foi
atendida para o SHA identificado. T01–T05 passaram no Windows x64 nas
condições registradas. As notas anteriores de confirmação ainda não executada
são históricas desta mesma M0.4 e são complementadas por esta evidência.
Isso não constitui aprovação de M0.4, G0 ou F0: aguardar revisão do responsável.
A documentação anterior de STATUS/handoff permanece no estado de validação
até o fechamento autorizado. Persistem os limites de escopo: console Debug,
sem janela/dispositivo GPU/renderização; falha real SDL_Init(0) não induzida
nesta validação. Evidência não equivale a distribuição Release ou outro SO.
O SHA validado não inclui este complemento documental, ainda em diff local;
não houve alteração no código/configuração que foi testado.

## F1 / M1.1 — Tentativa 1

Branch f1/m1.1-janela-inicializacao-grafica e base
cfea7e697f5e06002c2b738816343221a4025dbb, igual à main e origin/main
locais. O merge da F0 inclui 463a225, que registra aprovação do G0.
M0.1–M0.4 constam como Concluídas. Não havia plano F1 separado no
checkout. O overview e a especificação M1.1 orientaram o escopo.

Ambiente: Windows x64 versão 10.0.26300, Visual Studio 17 2022,
MSVC 19.44.35228.0, MSBuild 17.14.51, Windows SDK 10.0.26100.0,
Debug. SDL 3.4.2 estática e GLM 1.0.2 permanecem fixadas.

- M1.1-T01 — Passou. `cmake --preset windows-x64 --fresh` e
  `cmake --build --preset windows-debug --parallel 4`: retorno 0.
  Configure 62,8 s e geração 1,5 s. Executável produzido em
  `build/windows-x64/client/Debug/game_client.exe`.
- M1.1-T02 — Passou. `ctest --preset windows-debug --output-on-failure --no-tests=error`
  retornou 0, 3/3 em 1,20 s. SDL GPU link, GLM e smoke passaram.
  `& .\build\windows-x64\client\Debug\game_client.exe --smoke`
  imprimiu a única linha `Neural Game: inicializacao M0.1.` e retornou 0.
- M1.1-T03 — Aprovado. `& .\build\windows-x64\client\Debug\game_client.exe`
  abriu duas vezes com título `Neural Game - M1.1` e registrou
  `Neural Game: SDL GPU driver: direct3d12` nas duas execuções.
  A janela respondeu a Alt+F4 e ambas as execuções retornaram 0.
  A captura automatizada expirou em duas tentativas. Em 2026-12-04, o
  responsável confirmou manualmente o fundo azul-petróleo antes e depois de
  minimizar e restaurar. Após fechar pelo X, confirmou ExitCode 0 no
  PowerShell com Start-Process -Wait -PassThru.
- M1.1-T04 — Passou. `cmd.exe /d /c 'set SDL_VIDEO_DRIVER=m11_invalid&& build\windows-x64\client\Debug\game_client.exe'`
  emitiu em stderr `Neural Game: falha em SDL_Init(SDL_INIT_VIDEO): m11_invalid not available`
  e encerrou com 1. As demais falhas parciais foram inspecionadas:
  recursos adquiridos têm cleanup em ordem inversa. Na falha de
  aquisição da swapchain, o erro é emitido antes do cancelamento.
  Com textura adquirida, o buffer é submetido em vez de cancelado.
- M1.1-T05 — Passou. `cmake --preset windows-x64 -B build/m1.1-core-only -DNEURAL_GAME_BUILD_CLIENT=OFF`
  e `cmake --build build/m1.1-core-only --config Debug --target game_core`
  retornaram 0. Sem _deps nem entradas SDL3, GLM ou FETCHCONTENT no cache.
  Includes e vínculos do núcleo preservados.
- M1.1-T06 — Diff e arquivos novos revisados. `git diff --check` passou.
  Logs, downloads e artefatos permanecem sob build/, ignorado pelo Git.

M1.1 tecnicamente concluída. Integração à main confirmada em 36187ba. Nenhuma etapa da M1.2 iniciada.

## F1 / M1.2 — Tentativa 1

Aceite técnico posterior — M1.2 aprovada e registrada como Concluída no índice. Evidências T01–T07 acima.

Branch f1/m1.2-game-loop-delta-time, base
36187bacc4cb0ec625d8e6a59c57a84757ef82f6. Ancestralidade confirmada com
git merge-base --is-ancestor (0). Windows 10.0.26300 x64, VS 2022,
MSVC 19.44.35228.0, MSBuild 17.14.51, SDK 10.0.26100.0, Debug.
SDL 3.4.2 estática e GLM 1.0.2. Apenas a especificação já estava local.

| Teste | Comando e evidência |
|---|---|
| T01 | cmake --preset windows-x64 e cmake --build --preset windows-debug --parallel 4 retornaram 0. Configure 4,8 s e geração 1,7 s. |
| T02 | frame_delta_test passou via CTest. Amostras controladas cobrem primeiro delta, igualdade, 16 ms em segundos, limite exato, pausa de 2 s, recuperação, amostra invertida e recuperação seguinte. Sem consulta ao relógio ou espera no teste. |
| T03 | ctest --preset windows-debug --output-on-failure --no-tests=error retornou 0, 4/4 em 0,45 s. Smoke direto com --smoke imprimiu exatamente Neural Game: inicializacao M0.1. e retornou 0. |
| T04 | Duas execuções diretas no PowerShell de build/windows-x64/client/Debug/game_client.exe. Fundo azul-petróleo observado por captura da janela. Na segunda execução, minimizei pelo controle do sistema, restaurei e conferi o fundo. Fechei ambas pelo X. direct3d12 em ambas. RUN=1 EXIT=0 e RUN=2 EXIT=0. |
| T05 | cmd.exe /d /c 'set SDL_VIDEO_DRIVER=m12_invalid&& build\windows-x64\client\Debug\game_client.exe' emitiu Neural Game: falha em SDL_Init(SDL_INIT_VIDEO): m12_invalid not available e retornou 1. Por inspeção, a saída impede atualização/apresentação e textura ausente cancela o buffer e aguarda 8 ms antes de retomar os eventos. |
| T06 | cmake --preset windows-x64 -B build/m1.2-core-only -DNEURAL_GAME_BUILD_CLIENT=OFF e cmake --build build/m1.2-core-only --config Debug --target game_core retornaram 0. Sem _deps nem entradas SDL3, GLM ou FETCHCONTENT. O header novo usa somente a biblioteca padrão. |
| T07 | git diff --check, git status --short --untracked-files=all e git check-ignore confirmaram o escopo do diff e artefatos ignorados. |

Parecer técnico: pronta para revisão de aceitação. M1.2 em atualização.

## F1 / M1.3 — Tentativa 1

Branch f1/m1.3-plano-primitivas-tridimensionais, base
c38edd6537b6092cb51765bf9b87677c46b31145, igual a main e origin/main locais.
O merge do PR #7 integra a M1.2, registrada como Concluída. Windows
10.0.26300 x64, Visual Studio 2022, MSVC 19.44.35228.0, SDK 10.0.26100.0,
MSBuild 17.14.51, SDL 3.4.2 e GLM 1.0.2. DXC x64 do SDK, versão 1.8.2502.11.

- T01 passou. Configure em diretório novo com cmake --preset windows-x64
  -B build/m1.3-new, retorno 0, configure 48,4 s e geração 0,8 s.
  cmake --build build/m1.3-new --config Debug --parallel 4 gerou os dois
  headers DXIL com DXC. O primeiro build falhou pela captura da lambda
  do cilindro no MSVC. Após corrigir a captura, build e link retornaram 0.
  As execuções em C:/ usaram o exe por caminho absoluto, sem dependência
  do diretório corrente ou de arquivos de shader adjacentes.
- T02 passou. scene_mesh_test verificou 6/36/288 vértices, 2/12/96 triângulos
  não degenerados e layout de seis floats. Inspeção confirmou offsets,
  semânticas DXIL e culling desativado. Não há índices.
- T03 passou. ctest --test-dir build/m1.3-new -C Debug --output-on-failure
  --no-tests=error retornou 0, 5/5 em 0,79 s, incluindo delta, geometria,
  SDL GPU, GLM e smoke. game_client.exe --smoke direto devolveu exatamente
  Neural Game: inicializacao M0.1. e retornou 0.
- T04 passou. Captura da janela mostrou fundo azul-petróleo, chão verde,
  cubo laranja e cilindro azul-violeta. O cubo encobre a parte inferior
  esquerda do cilindro no centro da cena. A ordem confirmada no código
  é chão, cubo e cilindro. Ambas as execuções imprimiram direct3d12.
- T05 passou. Duas aberturas de game_client.exe por caminho absoluto no
  PowerShell em C:/. Fechadas pelo X com RUN=1 EXIT=0 e RUN=2 EXIT=0.
  Na segunda abertura, minimizei, restaurei e maximizei. As capturas
  confirmaram reapresentação e a mesma oclusão após restaurar e maximizar.
- T06 passou. cmd.exe /d /c 'set SDL_VIDEO_DRIVER=m13_invalid&& build\m1.3-new\client\Debug\game_client.exe'
  emitiu falha em SDL_Init(SDL_INIT_VIDEO): m13_invalid not available e
  retornou 1. Por inspeção, a limpeza cobre inicialização parcial, recursos
  carregados e textura temporariamente ausente. Falhas gráficas parciais
  não foram induzidas. Quando há textura adquirida, o buffer é submetido
  antes de retornar da falha para respeitar o contrato da swapchain.
- T07 passou. cmake --preset windows-x64 -B build/m1.3-core-only
  -DNEURAL_GAME_BUILD_CLIENT=OFF e cmake --build build/m1.3-core-only
  --config Debug --target game_core retornaram 0. Sem _deps ou entradas
  SDL3, GLM, FETCHCONTENT ou NEURAL_GAME_DXC no cache. Diff e arquivos
  novos revisados, git diff --check limpo e artefatos ignorados.

Pronta para revisão de aceitação. A F1 segue em andamento.

### Aceite técnico posterior da M1.3

O responsável aceitou tecnicamente a M1.3 com base nos resultados T01–T07
acima, na branch f1/m1.3-plano-primitivas-tridimensionais, sobre a base
c38edd6537b6092cb51765bf9b87677c46b31145. M1.3 Concluída. A F1 segue
em andamento.

## F1 / M1.4 — Tentativa 1

Branch f1/m1.4-camera-perspectiva, base a77d726ae7f1a077a365496e2783123791b5e82c,
igual a main e origin/main locais. PR #8 integra a M1.3 concluída.
Windows 10.0.26300 x64, VS 2022, MSVC 19.44.35228.0, MSBuild 17.14.51,
SDK 10.0.26100.0, SDL 3.4.2 e GLM 1.0.2. Debug.

- T01 passou. cmake --preset windows-x64 -B build/m1.4-new e
  cmake --build build/m1.4-new --config Debug --parallel 4 retornaram 0.
  Configure 48,8 s, geração 1,1 s. Os dois headers DXIL foram gerados e
  ligados ao cliente. Reflexão do shader confirma Camera em cb0,space1,
  column_major float4x4, offset 0 e tamanho 64. Cliente executado de C:/
  pelo caminho absoluto, relativo ao checkout build/m1.4-new/client/Debug/game_client.exe.
- T02 passou. scene_camera_test usa a mesma função da plataforma, pose
  assimétrica e tolerância 0,0001. Verifica eixo óptico central, near 0,
  far 1 em NDC, escala esperada pelo FOV, redução à metade ao dobrar
  distância, efeito do aspect e rejeição de largura ou altura zero.
- T03 passou. ctest --test-dir build/m1.4-new -C Debug --output-on-failure
  --no-tests=error retornou 0, com 6/6 em 0,71 s, incluindo geometria
  e delta. Execução direta do cliente com --smoke imprimiu exatamente
  Neural Game: inicializacao M0.1. e retornou 0.
- T04 passou. Capturas do desktop em direct3d12 mostraram chão verde,
  cubo laranja, cilindro azul-violeta e fundo azul-petróleo. O cubo,
  à direita do centro, encobre a parte inferior do cilindro. Ordem
  conferida no código: chão, cubo, cilindro. Pose (-5, 5, -8), alvo
  (0, 0.55, 0), up (0, 1, 0), FOV 42 graus, near 0.1 e far 50.
- T05 passou. Duas execuções diretas via PowerShell em C:/ pelo caminho
  absoluto. RUN=1 EXIT=0 e RUN=2 EXIT=0 ao fechar pelo X. Na segunda
  execução, minimizei, restaurei e maximizei. Capturas confirmaram cena
  e oclusão após restaurar e maximizar, sem estiramento visível.
  Drawable normal 960x540 (1,778). Maximizado 1920x1009 (1,903).
- T06 passou. cmd.exe /d /c 'set SDL_VIDEO_DRIVER=m14_invalid&& build\m1.4-new\client\Debug\game_client.exe'
  emitiu falha em SDL_Init(SDL_INIT_VIDEO): m14_invalid not available e
  retornou 1. Por inspeção, tamanho zero antes da aquisição pula a
  apresentação. Textura ausente cancela o buffer, aguarda e retoma eventos.
  Textura já adquirida deve ter seu buffer submetido mesmo sem passe.
  A textura de profundidade segue as dimensões adquiridas. Falhas
  parciais de GPU foram inspecionadas, sem indução.
- T07 passou. cmake --preset windows-x64 -B build/m1.4-core-only
  -DNEURAL_GAME_BUILD_CLIENT=OFF e cmake --build build/m1.4-core-only
  --config Debug --target game_core retornaram 0. Sem _deps nem entradas
  SDL3, GLM, FETCHCONTENT ou NEURAL_GAME_DXC no cache. Diff e arquivos
  novos revisados, git diff --check limpo e artefatos ignorados.

Pronta para revisão de aceitação. F1 em andamento.

### Aceite técnico posterior da M1.4

O responsável aceitou tecnicamente a M1.4 com base nas evidências T01–T07
da Tentativa 1 na branch f1/m1.4-camera-perspectiva, base
a77d726ae7f1a077a365496e2783123791b5e82c. A M1.4 está Concluída e a F1
segue em andamento.
