# Build e execução — F0

Requer Windows x64, Git, CMake >= 3.28, VS 2022 ou Build Tools 2022
com Desktop C++ e Windows SDK. PowerShell na raiz:

```powershell
cmake --list-presets=all
cmake --preset windows-x64
cmake --build --preset windows-debug
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

Esperado: `Neural Game: inicializacao M0.1.` e retorno 0.
Para repetir sem cache: `cmake --preset windows-x64 --fresh`.

## Ambiente observado — 2026-12-03

- Microsoft Windows 10.0.26300; arquitetura X64.
- Git 2.46.2.windows.1: `C:\Program Files\Git\cmd\git.exe`.
- CMake 3.31.6-msvc6: `C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`.
- VS Community 2022 17.14.39; instalação 17.14.37614.0: `C:\Program Files\Microsoft Visual Studio\2022\Community`.
- MSBuild 17.14.51+25f168cee: `MSBuild\Current\Bin\amd64\MSBuild.exe`, relativo à instalação VS.
- MSVC 19.44.35228.0: `VC\Tools\MSVC\14.44.35207\bin\Hostx64\x64\cl.exe`, relativo à instalação VS; toolset v143.
- SDK selecionado: 10.0.26100.0. Gerador Visual Studio 17 2022, x64, Debug.
- Executável: `C:\dev\neural-game\build\windows-x64\client\Debug\game_client.exe`.

O primeiro configure no sandbox falhou com MSB4184, acesso ao Registro
negado. Configure com --fresh e build passaram com permissão ampliada.
Nenhum componente foi instalado ou baixado na M0.1.

## M0.2 — Dependências e testes

O primeiro configure agora requer rede para os dois assets oficiais abaixo.
Não é necessário instalar SDL3 ou GLM globalmente. CMake baixa, verifica
SHA-256 e extrai em `<binaryDir>/_deps`. As releases foram conferidas nas
APIs `https://api.github.com/repos/libsdl-org/SDL/releases/tags/release-3.4.2`
e `https://api.github.com/repos/g-truc/glm/releases/tags/1.0.2` (prerelease=false).

| Dependência | Arquivo oficial | SHA-256 | Licença / vínculo |
|---|---|---|---|
| SDL 3.4.2 | [SDL3-3.4.2.tar.gz](https://github.com/libsdl-org/SDL/releases/download/release-3.4.2/SDL3-3.4.2.tar.gz) | `ef39a2e3f9a8a78296c40da701967dd1b0d0d6e267e483863ce70f8a03b4050c` | zlib, `LICENSE.txt`; `SDL3::SDL3-static` em `sdl_gpu_link_check` |
| GLM 1.0.2 | [glm-1.0.2.zip](https://github.com/g-truc/glm/releases/download/1.0.2/glm-1.0.2.zip) | `77fff075c5ab0caf076fade41558c5458d9a242aba2b2076bb72008bdb51a35e` | MIT escolhida entre MIT/Happy Bunny, `copying.txt`; header-only `glm::glm` em `glm_math_test` |

Comandos usuais na raiz, preservando os presets Windows x64/Debug:

```powershell
cmake --preset windows-x64
cmake --build --preset windows-debug
ctest --preset windows-debug
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

O build preset agora inclui game_client e as duas verificações.
`BUILD_TESTING` é ON por padrão (CTest). Com OFF, compile explicitamente
`game_client`, pois o preset de build inclui os alvos de teste.

### Reprodução exata da validação M0.2 em diretório novo

```powershell
if (Test-Path build/m0.2-windows-x64) { throw 'Escolha outro diretorio novo' }
cmake --preset windows-x64 -B build/m0.2-windows-x64 -DFETCHCONTENT_QUIET=OFF
cmake --build build/m0.2-windows-x64 --config Debug --target sdl_gpu_link_check glm_math_test game_client --parallel 4
ctest --test-dir build/m0.2-windows-x64 -C Debug --output-on-failure --no-tests=error -V
& .\build\m0.2-windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

MSVC/SDK/CMake/SO permanecem nas versões observadas acima, reconfirmadas
no configure M0.2. Execução local usou permissão ampliada para MSBuild/rede.
PkgConfig e LibUSB opcionais não foram encontrados; configure e build passaram.
O teste SDL somente enumera backends compilados (2 nesta máquina);
não cria dispositivo nem comprova suporte gráfico em execução.
O mapa está em `build/m0.2-windows-x64/tests/Debug/sdl_gpu_link_check.map`.
Logs locais (ignorados): `build/m0.2-evidence/{configure,build,ctest}.log`.

### Rede restrita

Em máquina com acesso, baixe os mesmos dois URLs e confira os SHA-256 acima
com `Get-FileHash -Algorithm SHA256`. Transfira os arquivos sem modificá-los
e confira novamente os hashes no destino antes de extrair. Extraia SDL para
uma pasta contendo seu CMakeLists.txt e GLM para outra com seu CMakeLists.txt.
Configure apontando explicitamente para essas fontes verificadas:

```powershell
cmake --preset windows-x64 -B build/offline -DFETCHCONTENT_SOURCE_DIR_SDL3=C:/deps/SDL3-3.4.2 -DFETCHCONTENT_SOURCE_DIR_GLM=C:/deps/glm
cmake --build build/offline --config Debug --target sdl_gpu_link_check glm_math_test game_client
ctest --test-dir build/offline -C Debug --output-on-failure --no-tests=error
```

Esse override não revalida o archive no FetchContent; a conferência manual
anterior dos hashes é obrigatória. Não foi usado na validação T01, que baixou
e verificou os arquivos diretamente em um build novo.

## M0.3 — Núcleo isolado e cliente com plataforma SDL

O modo padrão continua usando `windows-x64` / `windows-debug` (build e teste).
Agora game_client compõe game_core e game_platform. SDL é inicializada com
flags 0 e encerrada por RAII na thread principal; nenhum subsistema de vídeo
é iniciado. A mensagem de sucesso e o retorno 0 permanecem os da M0.1.
Se SDL_Init falhar, o cliente imprime `Neural Game: falha em SDL_Init(0): ...`
em stderr e retorna 1; SDL_Quit também é chamado nesse caminho.

### Somente game_core, sem dependências do cliente

```powershell
cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/core-only --config Debug --target game_core
```

O diretório pode ser novo e não precisa de cache SDL/GLM ou rede para obtê-las.
Neste modo, CMake não inclui Dependencies.cmake nem configura plataforma,
cliente ou testes SDL/GLM. Não cria `_deps`; somente C++ é necessário.
Artefato: `build/core-only/client/src/core/Debug/game_core.lib`.
Não use o build preset windows-debug para esse diretório: ele se refere ao
cliente padrão e aos testes. Não há testes CTest registrados no modo isolado;
isso é esperado e não substitui a regressão CTest do modo padrão.

### Comandos exatos da validação M0.3

```powershell
# Os dois diretórios abaixo estavam ausentes antes da validação.
cmake --preset windows-x64 -B build/m0.3-core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/m0.3-core-only --config Debug --target game_core
cmake --preset windows-x64 -B build/m0.3-windows-x64 -DFETCHCONTENT_QUIET=OFF
cmake --build build/m0.3-windows-x64 --config Debug --target game_client sdl_gpu_link_check glm_math_test --parallel 4
& .\build\m0.3-windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
ctest --test-dir build/m0.3-windows-x64 -C Debug --output-on-failure --no-tests=error -V
```

Ambiente Windows X64, CMake 3.31.6-msvc6, MSVC 19.44.35228.0 e SDK 10.0.26100.0
reconfirmados. Comandos MSBuild/rede usaram permissão ampliada nesta sessão.
Logs locais ignorados em `build/m0.3-evidence/`. Caminho de falha de SDL_Init(0)
revisado por inspeção; sem reprodução determinística de falha real neste ambiente.
Não se ativa outro subsistema ou adiciona-se uma opção de falha ao produto
para provocar erro artificial. Clone limpo/G0 permanece na M0.4.
