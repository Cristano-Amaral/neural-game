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
