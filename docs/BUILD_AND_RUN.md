# Build e execução — M0.1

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
Nenhum componente foi instalado ou baixado.
