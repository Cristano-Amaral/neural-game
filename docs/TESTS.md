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
