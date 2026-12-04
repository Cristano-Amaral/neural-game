# Índice de milestones

| Fase | Milestone | Status | Descrição | Objetos afetados | Alterações |
|---|---|---|---|---|---|
| F0 | M0.1 | Concluída | Fundação C++17/CMake; tentativa 1 aprovada pelo responsável em 2026-12-03 | game_client; CMakeLists.txt; CMakePresets.json; client/; tests/; .gitignore; README.md; docs/DECISIONS.md; docs/STATUS.md; docs/BUILD_AND_RUN.md; docs/TESTS.md; docs/INDEX_MILESTONES.md; docs/phases/F0.md | Console, presets Windows x64/Debug, marcadores, ignore e evidências T01–T05; aprovação do commit f73d5e8 e registro de fechamento |
| F0 | M0.2 | Concluída | [Dependências gráficas e matemáticas](milestones/F0/M0.2_Especificacao.md); integrada à base da M0.3 pelo merge 21a9d28 | CMakeLists.txt; CMakePresets.json; cmake/Dependencies.cmake; tests/{CMakeLists.txt,sdl_gpu_link_check.cpp,glm_math_test.cpp}; alvos SDL3-static, sdl_gpu_link_check, glm_math_test; README.md; docs/{DECISIONS,BUILD_AND_RUN,TESTS,STATUS,INDEX_MILESTONES}.md; docs/phases/F0.md; especificação M0.2 | FetchContent com releases/hashes fixos; SDL estática e GLM header-only; link SDL GPU, CTest e regressão game_client; remoção de tests/.gitkeep |
| F0 | M0.3 | Concluída | [Abstração mínima de plataforma](milestones/F0/M0.3_Especificacao.md); fechamento integrado pelo merge aacd8c9 | CMakeLists.txt; client/CMakeLists.txt; client/src/main.cpp; client/src/core/; client/src/platform/; alvos game_core, game_platform, game_client; README.md; docs/BUILD_AND_RUN.md; docs/DECISIONS.md; docs/TESTS.md; docs/STATUS.md; docs/phases/F0.md; especificação M0.3 | Núcleo C++17 isolado, opção NEURAL_GAME_BUILD_CLIENT, proprietário SDL RAII sem vídeo, regressões SDL GPU/GLM e documentação; remoção dos marcadores core/platform |
| F0 | M0.4 | Concluída | [Build e primeiro executável](milestones/F0/M0.4_Especificacao.md); candidata em validação, G0 pendente | tests/CMakeLists.txt; tests/game_client_smoke.cmake; game_client (testado sem alterar seu código); README.md; docs/BUILD_AND_RUN.md; docs/TESTS.md; docs/DECISIONS.md; docs/STATUS.md; docs/phases/F0.md; especificação M0.4 | Smoke real com saída/retorno/timeout; validação em clone novo da base mais arquivos candidatos; instruções e handoff G0; confirmação em clone do commit publicado pendente |

| F1 | M1.1 | Concluída | [Janela e inicialização gráfica](milestones/F1/M1.1_Especificacao.md) | game_client, game_platform, client/src/main.cpp, client/src/platform/, tests/game_client_smoke.cmake, README e docs | Janela SDL, fundo sólido via swapchain e smoke sem vídeo. T03 aprovado pelo responsável. Integração à main confirmada em 36187ba. |

| F1 | M1.2 | Concluída | [Game Loop e Delta Time](milestones/F1/M1.2_Especificacao.md) | game_platform, game_core, client/src/core/frame_delta.hpp, client/src/platform/, tests/frame_delta_test.cpp, tests/CMakeLists.txt, CMakePresets.json e docs | Eventos antes da atualização, delta monotônico limitado em segundos, apresentação preservada e teste determinístico. Aceite técnico com [evidências T01–T07](TESTS.md#f1--m12--tentativa-1). |

| F1 | M1.3 | Concluída | [Plano e primitivas tridimensionais](milestones/F1/M1.3_Especificacao.md) | game_platform, client/src/platform/scene_*, shaders/scene.hlsl, presets, scene_mesh_test e documentação | Cena estática com plano, cubo, cilindro, DXIL embutido e oclusão por profundidade. Aceite técnico com [evidências T01–T07](TESTS.md#f1--m13--tentativa-1). |

| F1 | M1.4 | Concluída | [Câmera em perspectiva](milestones/F1/M1.4_Especificacao.md) | game_platform, client/src/platform/scene_camera.hpp, shaders/scene.hlsl, scene_camera_test, CMake e documentação | Pose fixa, matriz de visão-projeção no vertex shader, aspect do drawable e testes CPU. Aceite técnico com [evidências T01–T07](TESTS.md#f1--m14--tentativa-1). |

| Status | Significado |
|---|---|
| Em atualização | Execução, revisão ou correção em andamento. |
| Concluída | Aceita após revisão pelo responsável. |
| Pendente | Ainda não iniciada; em geral fora do índice até começar. |
