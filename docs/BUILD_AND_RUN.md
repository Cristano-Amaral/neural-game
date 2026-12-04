# Build e execução — guia rápido

Requer Windows x64, Git, CMake >= 3.28, VS 2022 ou Build Tools 2022
com Desktop C++ e Windows SDK. PowerShell na raiz:

```powershell
cmake --list-presets=all
cmake --preset windows-x64
cmake --build --preset windows-debug
ctest --preset windows-debug --no-tests=error -V
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

A execução padrão abre a janela `Neural Game - M1.4` e aguarda o
fechamento pelo controle do sistema. O retorno esperado após fechar é 0.

Para uma verificação que termina sozinha, execute o smoke sem vídeo:

```powershell
& .\build\windows-x64\client\Debug\game_client.exe --smoke
$LASTEXITCODE
```

O smoke imprime `Neural Game: inicializacao M0.1.` e retorna 0.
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

## M0.4 — Reprodução em clone novo e confirmação do G0

Pré-requisitos: Windows x64, Git, CMake >= 3.28 e Visual Studio 2022 ou
Build Tools 2022 com Desktop C++ e Windows SDK. PowerShell comum basta;
o IDE não precisa estar aberto. O primeiro configure requer acesso aos
assets SDL/GLM fixados na tabela M0.2; não se exige instalação global delas.
Esta execução reconfirmou Windows 10.0.26300 X64, Git 2.46.2.windows.1,
CMake 3.31.6-msvc6, VS Community 17.14.37614.0, MSVC 19.44.35228.0,
MSBuild 17.14.51 e SDK 10.0.26100.0. Caminhos da toolchain permanecem os
registrados acima; comandos MSBuild/rede usaram permissão ampliada no harness.
SDL 3.4.2 estática (zlib) e GLM 1.0.2 header-only (MIT) preservadas, com os
mesmos URLs/SHA-256. C++17 por alvo; gerador Visual Studio 17 2022, x64, Debug.

### Candidata efetivamente executada, ainda sem commit M0.4

**TESTE REALIZADO COM COMMIT, PARA VERIFICAR O RESULTADO VÁ EM docs/TESTS.md**

O destino `build/m0.4-candidate` estava ausente. Foi feito clone local novo
sem cópia de build/cache, inicialmente limpo e em
`aacd8c9d98d9af1ecef034d117846ade5aa82f09`. Foram sobrepostos somente
`tests/CMakeLists.txt` e `tests/game_client_smoke.cmake` do checkout principal.
Hashes antes/depois da cópia conferidos; os documentos foram revisados no
checkout principal. Portanto, isto valida a base mais os dois arquivos
candidatos, não um commit contendo M0.4 e não um clone final limpo para G0.

Comandos usados (da raiz C:/dev/neural-game):

```powershell
git clone --no-local --single-branch --branch f0/m0.4-build-primeiro-executavel C:/dev/neural-game C:/dev/neural-game/build/m0.4-candidate
Copy-Item tests/CMakeLists.txt build/m0.4-candidate/tests/CMakeLists.txt
Copy-Item tests/game_client_smoke.cmake build/m0.4-candidate/tests/game_client_smoke.cmake
cmake --preset windows-x64 -S build/m0.4-candidate -B build/m0.4-candidate/build/windows-x64 -DFETCHCONTENT_QUIET=OFF
Push-Location build/m0.4-candidate
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --no-tests=error -V
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/core-only --config Debug --target game_core
git status --short --branch
Pop-Location
```

Binário real testado:
`C:\dev\neural-game\build\m0.4-candidate\build\windows-x64\client\Debug\game_client.exe`.
O modo isolado foi configurado em diretório novo antes do build completo,
sem `_deps` e sem entradas SDL/GLM/FetchContent no cache isolado.
Logs locais ignorados em `build/m0.4-evidence/`. A sequência acima agrupa
os mesmos comandos por finalidade; resultados e ordem observada em TESTS.md.

### Confirmação obrigatória após commit/push e antes do merge

Ainda não executada: a revisão versionada com M0.4 não existe nesta entrega.
No checkout da implementação, depois de publicar o commit a validar:

```powershell
$revisionToValidate = (git rev-parse HEAD).Trim()
$validationDir = Join-Path $PWD ('build/g0-versioned-' + $revisionToValidate.Substring(0, 8))
if (Test-Path $validationDir) { throw 'Use um destino novo, sem build/cache anterior' }
git clone --single-branch --branch f0/m0.4-build-primeiro-executavel https://github.com/Cristano-Amaral/neural-game.git $validationDir
if ($LASTEXITCODE -ne 0) { throw 'Clone falhou' }
Push-Location $validationDir
try {
    git checkout --detach $revisionToValidate
    if ($LASTEXITCODE -ne 0) { throw 'Revisao publicada nao encontrada' }
    git rev-parse HEAD
    if (git status --porcelain) { throw 'Clone inicial nao esta limpo' }
    cmake --preset windows-x64 -DFETCHCONTENT_QUIET=OFF
    if ($LASTEXITCODE -ne 0) { throw 'Configure falhou' }
    cmake --build --preset windows-debug --parallel 4
    if ($LASTEXITCODE -ne 0) { throw 'Build falhou' }
    ctest --preset windows-debug --no-tests=error -V
    if ($LASTEXITCODE -ne 0) { throw 'CTest falhou' }
    1..2 | ForEach-Object {
        & .\build\windows-x64\client\Debug\game_client.exe
        if ($LASTEXITCODE -ne 0) { throw 'Execucao direta falhou' }
    }
    cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
    if ($LASTEXITCODE -ne 0) { throw 'Configure isolado falhou' }
    cmake --build build/core-only --config Debug --target game_core
    if ($LASTEXITCODE -ne 0) { throw 'Build isolado falhou' }
    if (Test-Path build/core-only/_deps) { throw 'Dependencias no modo isolado' }
    if (Select-String build/core-only/CMakeCache.txt -Pattern 'FETCHCONTENT|SDL3|GLM') { throw 'Cache isolado inesperado' }
    git status --short --branch
    if (git status --porcelain) { throw 'Clone final nao esta limpo' }
} finally {
    Pop-Location
}
```

Registrar a revisão completa, as saídas/códigos e a limpeza no relatório
complementar de TESTS.md antes do merge. O smoke exige a mensagem e retorno 0;
as duas execuções diretas também devem mostrar a mensagem da M0.1.
Não copiar arquivos locais para esse clone versionado. Aprovação de M0.4 e G0
pertence ao responsável; F0 continua em validação até o G0 aprovado.

## F1 / M1.1 — Janela SDL GPU

Pré-requisitos: Windows x64 com desktop e driver compatível com SDL GPU, VS
2022 com Desktop C++, Windows SDK, Git e CMake 3.28 ou superior. SDL 3.4.2
estática e GLM 1.0.2 continuam fixadas conforme a tabela da F0.

```powershell
cmake --preset windows-x64 --fresh
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --output-on-failure --no-tests=error
& .\build\windows-x64\client\Debug\game_client.exe --smoke
$LASTEXITCODE
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

No modo padrão, confira o título Neural Game - M1.1, o fundo azul-petróleo e o
driver GPU no terminal. Minimize, restaure e feche pelo controle do sistema.
Repita a abertura e o fechamento. Cada saída deve retornar 0. O modo
--smoke imprime exatamente Neural Game: inicializacao M0.1. e retorna 0.

```powershell
cmd.exe /d /c 'set SDL_VIDEO_DRIVER=m11_invalid&& build\windows-x64\client\Debug\game_client.exe'
$LASTEXITCODE
cmake --preset windows-x64 -B build/m1.1-core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/m1.1-core-only --config Debug --target game_core
```

A falha controlada deve indicar SDL_Init(SDL_INIT_VIDEO) e retornar 1.
Use um diretório novo para validar o núcleo. Confira ausência de _deps
e de entradas SDL3, GLM ou FETCHCONTENT no cache isolado.

## F1 / M1.2 — Verificação de delta

O preset windows-debug inclui frame_delta_test. Após o build, use
`ctest --preset windows-debug --output-on-failure --no-tests=error` para a
suíte completa ou acrescente `-R '^frame_delta_test$'` para isolar o teste.
O roteiro gráfico e o smoke da M1.1 continuam aplicáveis.

## F1 / M1.3 — Cena estática

Para compilar o cliente gráfico, instale o DXC do Windows SDK. A validação
usou SDK 10.0.26100.0 x64 e dxcompiler 1.8.2502.11, fornecidos pelo instalador
do Visual Studio. O CMake procura dxc no PATH e no SDK selecionado. Se
necessário, use -DNEURAL_GAME_DXC=C:/caminho/dxc.exe no configure.

O build compila client/src/platform/shaders/scene.hlsl duas vezes com
-T vs_6_0 -E vertex_main e -T ps_6_0 -E fragment_main. As opções -Fh e -Vn
geram os arrays scene_vs e scene_ps em headers sob o diretório de build.
O executável incorpora o DXIL na ligação. O diretório corrente e arquivos
de shaders externos não são necessários durante a execução. O smoke
executa sem vídeo e o modo core-only pula a procura pelo DXC.

```powershell
cmake --preset windows-x64 -B build/m1.3-new
cmake --build build/m1.3-new --config Debug --parallel 4
ctest --test-dir build/m1.3-new -C Debug --output-on-failure --no-tests=error
& .\build\m1.3-new\client\Debug\game_client.exe --smoke
& .\build\m1.3-new\client\Debug\game_client.exe
$LASTEXITCODE
```

Na janela, observe chão verde, cubo laranja e cilindro azul-violeta sobre
fundo azul-petróleo. Na região central, o cubo cobre a parte inferior
esquerda do cilindro, desenhado por último. Feche pelo X, reabra, minimize,
restaure e maximize. Confira a mesma sobreposição e saída 0 nas duas rodadas.
O caminho gráfico requer um driver capaz de executar DXIL, como Direct3D 12.

## F1 / M1.4 — Perspectiva e redimensionamento

A geração DXIL segue o procedimento da M1.3. A câmera usa GLM já fixado
e o CTest inclui scene_camera_test, que executa sem GPU.

```powershell
cmake --preset windows-x64 -B build/m1.4-new
cmake --build build/m1.4-new --config Debug --parallel 4
ctest --test-dir build/m1.4-new -C Debug --output-on-failure --no-tests=error
& .\build\m1.4-new\client\Debug\game_client.exe --smoke
$client = (Resolve-Path build/m1.4-new/client/Debug/game_client.exe).Path
Push-Location C:/
try { & $client; $LASTEXITCODE } finally { Pop-Location }
```

Confira as três formas e a oclusão do cilindro pelo cubo, com ordem
chão, cubo, cilindro. Repita a abertura, maximize ou redimensione,
minimize, restaure e feche pelo X. O terminal informa driver e drawable
em pixels. A cena deve manter as proporções e retornar 0 nas duas rodadas.
