---
name: neural-game-build
description: "Use para configurar ou diagnosticar CMake, MSVC, SDL3, SDL GPU, GLM, build isolado de game_core e validação Windows da F0."
---

# Build do Neural Game

1. Leia o escopo da milestone e verifique quais alvos, presets e comandos já existem. Se a estrutura estiver pendente, trate nomes e versões como propostas.
2. Identifique plataforma, arquitetura, CMake, gerador, compilador, SDK, configuração e revisão. Na F0, use Windows x64 e a configuração Debug acordada como referência.
3. Ao integrar dependências na milestone apropriada, preserve versões fixadas, origem, hashes, licenças e opções de vinculação. Teste por alvo. Distinga obtenção, compilação, ligação e inicialização.
4. Na verificação de SDL GPU da F0, use uma referência que o linker precise resolver. Separe essa evidência de qualquer verificação de driver, janela, pipeline ou shaders, que pertence à F1. Para GLM, confira uma operação conhecida contra o resultado esperado.
5. Para isolamento do núcleo, configure em diretório de build separado com o cliente desabilitado. Compile o alvo do núcleo e confira includes e dependências sem resolver bibliotecas do cliente.
6. Para o G0, reproduza as instruções publicadas em clone limpo no Windows x64. Execute CTest e o binário diretamente conforme o plano, com timeout e código de saída observável. Registre revisão, comandos, versões e limitações. Um build em outro sistema fornece evidência auxiliar.
