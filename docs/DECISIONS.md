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

Status: aceita; M0.2 integrada e Concluída na base `21a9d28` da M0.3.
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

## ADR-003 — Núcleo portátil e proprietário SDL concreto

Status: aceita; M0.3 Concluída e integrada pelo merge `aacd8c9`.
Base: `21a9d28419b1004407ebd13919c2d47ae5f93632`.

`game_core` é biblioteca estática C++17 com apenas `startup_message()`:
retorna uma string_view de armazenamento estático com a mensagem já aceita
na M0.1. Não se adicionam regras, estado ou interfaces sem demanda.
Includes públicos/privados e links do núcleo não usam SDL, GLM, SO ou rede.

`main.cpp` compõe o núcleo com `game_platform`, biblioteca estática concreta.
Seu header expõe bool/string_view e um proprietário RAII não copiável nem
movível. Chamadas SDL ficam no .cpp; SDL3::SDL3-static é dependência PRIVATE
da plataforma. O cliente recebe o vínculo estático necessário ao link final,
sem receber includes SDL como requisito de compilação.

O proprietário é local em main: SDL_SetMainReady precede SDL_Init(0),
sem subsistema opcional, incluindo vídeo. SDL_MAIN_HANDLED permanece privado
à implementação. O destrutor chama SDL_Quit no sucesso e na falha, na mesma
thread principal. Em falha, main imprime diagnóstico SDL em stderr e retorna 1;
no sucesso imprime a mensagem original e retorna 0. O string_view de erro
referencia o buffer SDL, consumido antes do destrutor; não é persistido.
SDL_Quit após erro de inicialização é permitido pelo contrato da release.

`NEURAL_GAME_BUILD_CLIENT=OFF` pula enable_language(C), Dependencies.cmake,
cliente/plataforma e testes dependentes de SDL/GLM. O núcleo sempre existe.
CTest pode continuar habilitado sem registrar testes no modo isolado;
BUILD_TESTING=OFF sozinho não é o modo de isolamento.
Presets, versões e hashes da M0.2 permanecem inalterados.
Sem abstração virtual ou interface genérica: há somente a fronteira concreta
necessária ao ciclo de vida atual. Janela/GPU/loop e G0 permanecem fora do escopo.

## ADR-004 — Smoke test com retorno e saída obrigatórios

Status: implementada; em validação na M0.4, tentativa 1, 2026-12-03.
CTest chama um script CMake com `$<TARGET_FILE:game_client>`, resolvendo o
executável da configuração selecionada. O script executa o binário real,
exige retorno exatamente 0 e stdout igual à mensagem aceita na M0.1
(normalizando CRLF para LF). Processo limitado a 5 s, teste CTest a 10 s.
Ambos os critérios são verificados explicitamente, sem depender somente de
regex de saída. Não há framework externo, alteração de produto ou dependência
nova; testes SDL GPU/GLM e modo sem cliente permanecem preservados.
Evidência de candidata em diff local não substitui clone limpo da revisão
versionada para G0; validação final permanece pendente após commit/push.

## ADR-005 — Apresentação mínima na M1.1

A plataforma concentra vídeo, janela, dispositivo, vínculo e apresentação.
SDL escolhe entre os formatos DXIL e SPIR-V aceitos pelo cliente. O passe
limpa e armazena a textura da swapchain, sem pipeline de desenho. A espera
por eventos limita a frequência de tentativas quando a textura está
temporariamente indisponível. Nesse caso o command buffer é cancelado
antes de tentar novamente. Após adquirir uma textura, o buffer é submetido.
A limpeza libera o vínculo, destrói dispositivo e janela, e encerra SDL.
O modo --smoke preserva inicialização SDL sem vídeo e o contrato da F0.

## M1.2 — Tempo do frame

O núcleo recebe amostras de steady_clock e devolve segundos entre amostras,
limitados a [0, 0,100]. A primeira amostra retorna zero. A referência recebe
cada instante real, inclusive após saturação. A plataforma consulta o relógio
após processar eventos e verificar o encerramento. A atualização ainda é vazia.
A indisponibilidade da textura cancela o buffer e faz uma pausa de 8 ms antes
de voltar ao processamento de eventos.

## M1.3 — Desenho estático e profundidade

Y é vertical e o chão ocupa X/Z. O vertex shader aplica um enquadramento
ortográfico oblíquo fixo com w=1 e profundidade de 0 a 1. O viewport mantém
16:9 dentro do drawable. A ordem é chão, cubo próximo, cilindro distante.
D32_FLOAT é limpo em 1 a cada passe, com teste LESS e escrita habilitada.
Culling está desativado. As malhas usam triângulos sem índices e dois
atributos float3, posição e cor, alinhados com TEXCOORD0 e TEXCOORD1.
Shaders e buffer de vértices são preparados antes do loop. A textura de
profundidade é substituída quando as dimensões do drawable mudam.
A plataforma libera textura, buffer e pipeline antes do vínculo e dispositivo.
DXIL é gerado pelo DXC do Windows SDK e embutido no executável.

## M1.4 — Câmera em perspectiva

Câmera e matemática GLM ficam no cliente. Y é vertical, chão em X/Z e
visão de mão direita, com frente em -Z no espaço de visão. Posição
(-5, 5, -8), alvo (0, 0,55, 0), vertical (0, 1, 0), FOV vertical de 42°
convertido para radianos, near 0,1 e far 50, em unidades da cena.
GLM lookAtRH e perspectiveRH_ZO compõem P * V para vetores-coluna.
As malhas estão em coordenadas de mundo, com modelo identidade.
NDC Z vai de 0 a 1. D32_FLOAT, limpeza em 1 e LESS permanecem da M1.3.

O vertex shader DXIL declara um cbuffer em b0, space1, conforme o
contrato de uniformes de vértice da SDL GPU. O slot 0 recebe os 64 bytes
de glm::value_ptr(mat4), em colunas, como column_major float4x4.
mul(view_projection, float4(position, 1)) usa vetores-coluna, sem
transposição. O fragment shader declara zero buffers de uniformes.
A projeção é recalculada pelos pixels da textura quando o tamanho muda.
Drawable ausente ou zero pula desenho, retoma eventos e preserva RAII.
