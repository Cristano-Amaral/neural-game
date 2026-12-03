# Neural Game — Overview e especificações gerais

**Documento de referência do projeto | Revisão inicial 1.0**  
**Produto:** jogo próprio de fantasia multiplayer em mundo aberto de escala planetária  
**Primeira entrega:** v0.0.1 — Genesis (prova de conceito)  
**Situação:** planejamento; implementação ainda não iniciada neste novo projeto  
**Nomenclatura:** Neural Game, Neural World Lab (laboratório) e Genesis (primeira versão) são nomes provisórios, não marcas definitivas.

---

## 1. Finalidade deste documento

Este documento consolida a visão, as decisões, as restrições, a arquitetura de referência, o roadmap e o método de desenvolvimento acordados. Deve ser utilizado como contexto global do projeto no ChatGPT e como referência pelos agentes de programação.

O desenvolvimento será conduzido por fases. Cada fase terá um chat próprio, no qual serão refinadas as milestones, definidos os critérios de aceitação, produzidos prompts de execução para os agentes de código e avaliados os feedbacks reais da implementação. Uma milestone só será considerada concluída após revisão das evidências e dos testes pertinentes.

O overview não é uma especificação imutável de todas as versões futuras. As decisões consolidadas são requisitos de direção; as escolhas técnicas propostas podem ser revisadas com evidências. As estimativas são orçamentárias e não garantem que uma hipótese científica será confirmada.

## 2. Identidade e visão do produto

O produto será um jogo multiplayer de fantasia, ambientado em um mundo aberto massivo, com dimensão de referência comparável à Terra e potencial de expansão procedural. O jogo será construído do zero, independentemente do jogo de plataforma experimental anterior.

O projeto nasce com uma estratégia **game-first**: desenvolver um jogo concreto, e não uma engine generalista. O runtime, o editor integrado, o renderizador, o compilador de assets, os protocolos e a infraestrutura poderão ser extraídos como componentes reutilizáveis quando houver maturidade e necessidade real. A possibilidade de formar um ecossistema de engine no futuro não é uma obrigação da primeira versão.

A inovação pretendida é separar a simulação e a estrutura de um mundo virtual da produção, armazenamento, distribuição e reconstrução de sua aparência. A inteligência artificial será utilizada onde oferecer vantagens mensuráveis; não será exigida em operações nas quais a renderização convencional seja mais eficiente.

| Aspecto | Direção |
|---|---|
| Gênero | Fantasia; identidade artística, narrativa e regras específicas ainda a definir |
| Mundo | Aberto, massivo, persistente e proceduralmente expansível na visão de longo prazo |
| Escala | Referência planetária, comparável à Terra; não uma obrigação de área implementada na POC |
| Topologia | Em aberto: plano expansível, planeta finito, múltiplos reinos/planetas ou outro modelo |
| Multiplayer | Autoridade do servidor, simulação distribuível e área de interesse, futuramente |
| Jogabilidade | Resposta local aos comandos; validação remota quando a mecânica exigir |
| Visual | Híbrido, com caminhos estrutural, convencional e neural intercambiáveis |
| Runtime | C++ nativo, independente de plataforma sempre que viável |
| Editor | Integrado ao próprio jogo, em modo debug/desenvolvimento |
| Plataformas | Windows inicialmente; Linux, macOS, consoles, Android e iOS como alvos futuros |
| Organização | Projeto independente, sem dependências obrigatórias de outros produtos da LucidMad |

Não estão definidos nesta etapa o nome comercial, a perspectiva definitiva do jogador, o combate, a economia, as classes, a narrativa, a geografia, a quantidade de jogadores por região, os requisitos mínimos de hardware, a estratégia de monetização ou o licenciamento final.

## 3. Princípios arquiteturais

1. **Game-first:** o jogo determina as necessidades técnicas; não implementar funcionalidades genéricas sem um caso concreto.
2. **Structural-first:** geometria estrutural, identidade, posição e estado existem independentemente da aparência.
3. **Neural-ready:** o processamento neural é um fornecedor de recursos ou um caminho de renderização substituível, nunca a autoridade sobre as regras.
4. **Local-first:** não incluir chamadas ao servidor visual no caminho crítico da resposta aos comandos. Multiplayer futuro utiliza previsão e reconciliação, sem confiar no cliente para decisões autoritativas.
5. **Platform-agnostic:** o núcleo não importa APIs específicas de Windows, Android, iOS ou consoles. Adaptações ficam nas fronteiras.
6. **World-scale-ready:** evitar decisões que impeçam coordenadas de larga escala, particionamento espacial ou expansão procedural.
7. **Multiplayer-ready:** identidades estáveis, estado explícito e separação entre canais visual e gameplay.
8. **Debug-driven:** o próprio executável terá ferramentas de inspeção e, progressivamente, edição.
9. **Evolutive architecture / YAGNI:** implementar apenas a abstração necessária no presente; não criar dezenas de serviços ou interfaces vazias.
10. **Evidence-driven:** decisões de otimização, investimento e adoção de IA dependem de testes reproduzíveis, não de promessas de desempenho.
11. **Secure by design:** separar conteúdo público/distribuível de fontes, modelos e algoritmos privados; assumir que tudo que chega ao cliente pode ser analisado.
12. **Graceful degradation:** quando os recursos visuais remotos falharem, manter a representação local estrutural sempre que possível.

## 4. Hipóteses de pesquisa

| ID | Hipótese | O que a POC deve demonstrar | O que permanece para pesquisa posterior |
|---|---|---|---|
| H01 | Estrutura e aparência independentes | Mesmo objeto/câmera/posição com visual estrutural e material recebido | Mundos complexos, assets de múltiplas representações e contratos mais ricos |
| H02 | Processamento visual remoto reutilizável | Dois clientes recebem a mesma representação produzida pelo servidor | Escalabilidade real, reuso entre regiões, ambientes dinâmicos |
| H03 | Latência visual desacoplada do gameplay | Câmera e loop continuam durante atraso, falha e recuperação | Latência input-to-photon instrumental, multiplayer real, redes móveis |
| H04 | IA como parte do pipeline visual | Uma inferência real de modelo existente produz recurso aplicado à geometria | Reconstrução 3D neural, renderização de frames, consistência temporal |
| H05 | Menor exposição de propriedade intelectual | Fontes/modelo de geração não fazem parte do cliente distribuído | Resistência a extração, segurança comercial, controle de licenças |
| H06 | Menor custo gráfico local | Coletar referência inicial e custo de carregar/aplicar recursos | Demonstrar ganho com qualidade visual equivalente em hardware variado |
| H07 | Menor custo de infraestrutura que renderização remota por sessão | Contar gerações e reuso em dois clientes | Benchmark econômico com centenas de jogadores e tráfego real |
| H08 | Portabilidade | Separação do núcleo e dependências de plataforma; build desktop inicial | Builds reais, validação de SDKs, desempenho, certificação e distribuição |

**Limite científico da primeira versão:** receber uma textura/material PNG produzido ou melhorado por IA valida o pipeline de distribuição e integração neural, mas não demonstra que uma IA renderiza integralmente o cenário em tempo real, que elimina a necessidade de GPU potente, nem que o resultado é mais barato que uma solução gráfica tradicional. A comparação posterior deve incluir assets convencionais comprimidos, LOD, cache e CDN para isolar o benefício efetivamente neural.

## 5. Escopo fechado da v0.0.1 — Genesis

### 5.1. Experiência do usuário

Ao abrir o cliente, o usuário vê uma janela de jogo 3D com um piso/plano e poucos objetos (por exemplo, cubo, esfera e cilindro). Uma câmera em perspectiva navega pelo cenário usando as setas. O loop local atualiza os comandos, a câmera e a renderização sem depender do servidor visual.

O usuário pode alternar entre o visual estrutural básico e a aparência aplicada com recursos recebidos do servidor. Se o recurso ainda não tiver chegado, estiver inválido ou o servidor estiver indisponível, os objetos continuam visíveis no modo básico. Dois clientes independentes podem abrir o mesmo cenário e reutilizar um recurso visual do mesmo servidor. Ao final, um recurso produzido por inferência de IA real substitui ou complementa o recurso convencional do teste.

**Proposta de controles mínimos a confirmar em F1:** seta para cima/baixo avança/recua no plano horizontal; esquerda/direita gira a câmera em yaw; perspectiva e altura inicial fixas. Ações abstratas (`MoveForward`, `MoveBackward`, `TurnLeft`, `TurnRight`) ficam separadas do teclado. Um comando de alternância de debug e um comando de alternância visual poderão ser mapeados, por exemplo, para F1 e F2. Não há mouse obrigatório, câmera seguindo personagem, salto ou gravidade nesta versão.

### 5.2. Entregáveis obrigatórios

- Executável cliente C++ nativo compilável e executável em Windows.
- Cenário 3D mínimo com perspectiva, profundidade, poucos elementos e identificadores estáveis.
- Game loop e navegação por teclado independentes do servidor visual.
- Contratos mínimos de mundo/região/posição/identidade/recurso visual.
- Dois modos visuais iniciais: estrutural e aparência com recurso recebido (origem convencional ou neural).
- Servidor visual Python acessível em rede local, com contrato versionado.
- Transferência assíncrona de recursos e aplicação segura no cliente.
- Cache de recursos do servidor e deduplicação das solicitações concorrentes para a mesma chave.
- Teste de dois clientes com câmeras próprias, sem sincronização de jogadores.
- Teste de atraso, indisponibilidade e recuperação sem congelar o loop.
- Primeiro experimento de IA real, com modelo existente e sem treinamento próprio.
- Telemetria básica e documentação de compilação, execução, testes e limitações.

### 5.3. Fora do escopo obrigatório

Personagem controlável, esqueleto, animação, física, gravidade, colisões, combate, NPCs, inventário, missões, áudio, partículas, chunks funcionais, geração procedural, terrenos planetários, origem flutuante implementada, sincronização multiplayer, servidores de gameplay, persistência de mundo, editor de entidades completo, autenticação comercial, DRM, CDN, banco de dados, Redis, Kubernetes, Docker obrigatório, treinamento de modelos próprios, Gaussian Splatting, renderização neural integral, fotorrealismo, builds para consoles e celulares, marketplace, monetização e SDK de engine generalista.

Os contratos podem prever evolução, mas não devem gerar implementações de funcionalidades fora de escopo. Nenhum agente pode acrescentá-las por iniciativa própria.

## 6. Arquitetura de referência

### 6.1. Separação das quatro camadas do mundo

| Camada | Responsabilidade | Na POC |
|---|---|---|
| Logical World | Regras, entidades, eventos, estado e interação | Estado mínimo da cena e câmera |
| Structural World | Posições, volumes, geometria, futura física e organização espacial | Primitivas e uma região lógica |
| Visual World | Identidade, materiais, recursos visuais, representações neurais | IDs de recursos, material básico e material remoto |
| Perceptual World | Perspectiva, visibilidade, composição e pixels | Renderização local de cada câmera |

A camada visual não altera a posição, a identidade, a silhueta relevante ou o estado lógico por conta própria. Detalhes visuais sem relevância mecânica poderão ser produzidos ou refinados pela IA. Elementos relevantes para interação deverão existir na estrutura antes da representação visual.

### 6.2. Topologia inicial

```text
CLIENTE A (C++)                              CLIENTE B (C++)
Game Loop                                    Game Loop
Input / Camera                               Input / Camera
Scene / Structural World                     Scene / Structural World
Visual Resource Manager                      Visual Resource Manager
Renderer + fallback local                    Renderer + fallback local
        |                                           |
        +----- HTTP assíncrono / protocolo v1 -------+
                             |
                    VISUAL SERVER (Python)
                    Resource API
                    Visual Provider
                    Neural Provider (F5)
                    Shared Cache / deduplicação
                    Recursos compilados
```

Não há Game Server autoritativo nesta POC. O Visual Server não controla a câmera, a geometria lógica ou as ações dos clientes; apenas fornece recursos visuais. Os clientes são sessões independentes. A futura infraestrutura multiplayer será adicionada separadamente.

### 6.3. Responsabilidades do cliente

| Módulo | Responsabilidade |
|---|---|
| App / Game Loop | Inicialização, atualização, renderização, encerramento |
| Game Core | Estado e lógica local mínima, sem APIs específicas do SO |
| Input | Transformar entrada física em ações abstratas |
| Camera | Posição, orientação, projeção e navegação |
| Scene | Entidades mínimas, transformações e referências visuais |
| Renderer | Transformar a cena em comandos gráficos; caminho estrutural e material aplicado |
| Visual Resource Manager | Solicitar, receber, validar e disponibilizar recursos; deduplicar localmente se necessário |
| Network | Transporte assíncrono, timeout, erros e entrega de resultados |
| Platform | Janela, eventos, entrada, gráficos, armazenamento e ciclo de vida conforme necessários |
| Debug | Estado do servidor, modo visual, métricas e diagnóstico |

Não é necessário criar ECS completo, scene graph genérico, framework de plugins ou APIs abstratas para tudo. Estruturas simples e contratos claros são suficientes até existir demanda concreta.

### 6.4. Responsabilidades do servidor visual

- Identificar e versionar recursos e suas representações.
- Gerar ou carregar a representação solicitada através de um fornecedor substituível.
- Na F3, fornecer material convencional para validar o transporte.
- Na F5, realizar inferência real de modelo existente para produzir um recurso derivado.
- Persistir o resultado em cache e reutilizá-lo enquanto válido.
- Consolidar solicitações concorrentes para a mesma chave (single-flight), evitando recomputação desnecessária.
- Informar sucesso, falha, estado, versão e métricas suficientes para a POC.
- Manter fontes e modelo de geração fora da distribuição do cliente.

Servidor inicial simples: um processo FastAPI, um cache local em disco e, se necessário, uma execução de trabalho em thread/processo separado. Não criar um cluster de GPU, fila distribuída ou banco de dados nessa etapa.

### 6.5. Game loop e processamento assíncrono

```text
while (running):
    coletar eventos e ações
    calcular delta time (com limite razoável)
    atualizar estado local e câmera
    consumir apenas resultados de recursos já prontos
    renderizar cena com recurso válido ou fallback
    apresentar frame
```

A rede e a inferência não podem bloquear esse fluxo. Nenhuma chamada de rede síncrona, espera de future, retry ou operação pesada de disco/decodificação deve ser executada no caminho crítico do frame. Transferência de recursos à GPU deve respeitar as restrições de thread do backend e evitar trabalho ilimitado por frame. Para a POC, uma fila simples de resultados e um orçamento pequeno de aplicação são suficientes.

Atraso visual não é sinônimo de atraso na jogabilidade. O recurso pode demorar a chegar, mas a câmera continua utilizando os dados disponíveis. Quando a física existir, será avaliada uma atualização com passo fixo, independente da renderização.

## 7. Stack e portabilidade

| Tecnologia | Uso inicial |
|---|---|
| C++17 | Núcleo e cliente nativo; padrão inicial proposto |
| CMake | Build, dependências e separação dos alvos |
| SDL3 | Janela, entrada, ciclo de vida e abstrações de plataforma |
| SDL GPU | Backend gráfico inicial proposto; encapsulado atrás de interface pequena |
| GLM | Vetores, matrizes e transformações |
| libcurl | Transporte HTTP inicial de desktop; isolado atrás da interface de rede |
| JSON | Mensagens e metadados versionados; serialização explícita |
| Python | Servidor e pesquisa neural |
| FastAPI | API do servidor visual |
| PyTorch ou runtime compatível | Inferência de modelo existente; escolha final na F5 |
| Dear ImGui | Candidato ao debug/editor; somente se necessário para o escopo atual |
| Git | Versionamento e rastreabilidade |

As dependências exatas, versões, licenças, compilador e método de obtenção serão definidos em F0, registrados e fixados de maneira reproduzível. O backend SDL GPU é o caminho inicial, não uma dependência estrutural inevitável. bgfx, APIs nativas ou outros backends poderão ser avaliados se surgirem limitações reais; não implementar dois em paralelo nesta POC.

### Regras de portabilidade

- Nenhuma API Win32 ou dependência gráfica específica do SO dentro do Game Core.
- CMake por alvos, includes e dependências explícitos. Núcleo sem dependência de SDL, GPU ou rede sempre que possível.
- Entrada abstrata; mapeamentos futuros para controle, toque e teclado.
- Isolar janela, backend gráfico, transporte, armazenamento e particularidades de lifecycle.
- Não exigir CUDA, Tensor Cores ou runtime proprietário de IA no cliente da POC. O servidor pode usar GPU, se disponível, ou CPU quando viável.
- Evitar serialização binária de structs C++ nativos, paths absolutos, pressupostos de endian/arquitetura e acesso direto a armazenamento específico de plataforma.
- Shaders e pipeline devem ficar isolados; formatos/compilação por backend serão tratados quando necessários. C++ e SDL não garantem que um shader ou biblioteca de desktop funcione automaticamente em consoles.
- Suporte a consoles depende de SDKs, contratos, licenças e certificações dos fabricantes. Android/iOS exigirão builds, testes em dispositivos, lifecycle, controles e restrições de memória próprios.
- Windows é o alvo efetivamente exigido na primeira versão. Preparação arquitetural não equivale a suporte comprovado às demais plataformas.

## 8. Contratos de mundo e identidade

### 8.1. Escala espacial

Unidades de referência propostas: metros; sistema cartesiano local, Y para cima e convenção de orientação documentada na F1/F2. A POC possui uma única região lógica e origem fixa. O tamanho da região, a organização espacial final e a dimensão física do mapa não devem ser congelados agora.

A representação global poderá combinar identificador de região (ou índices de 64 bits em um futuro particionamento) com posição local em dupla precisão. O renderizador trabalha com posições relativas à origem local, em precisão adequada à GPU. O tipo de posição deve ser encapsulado em uma fronteira pequena, para não acoplar todas as regras a um grid plano.

```cpp
// Ilustrativo: uma opção futura para mundo particionado em regiões cartesianas.
// Não é uma assinatura obrigatória para toda topologia do mundo.
struct WorldPosition {
    std::int64_t regionX, regionY, regionZ;
    double localX, localY, localZ;
};
```

Não implementar chunks, rebasing/origem flutuante ou planeta esférico agora. A região inicial é um identificador lógico, não uma chunk carregável. Um mundo do tamanho da Terra é finito se esférico; a expansão ilimitada pode ser representada por outras topologias ou reinos. A escolha será registrada antes do desenvolvimento de larga escala.

### 8.2. Identificadores mínimos

| Campo conceitual | Finalidade |
|---|---|
| `worldId` | Identidade do mundo |
| `regionId` | Identidade lógica da região |
| `entityId` | Identidade estável da entidade, independente do índice em memória |
| `visualAssetId` | Referência a uma aparência compartilhável |
| `assetVersion` | Versão do recurso visual |
| `worldSeed` | Campo reservado à geração procedural futura |
| `generatorVersion` | Campo reservado à reprodução de mundos futuros |
| `protocolVersion` | Compatibilidade do contrato de comunicação |

IDs da POC podem ser strings simples e estáveis (ex.: `world_001`, `region_000`, `cube_001`, `stone_001`). Não é necessário UUID ou serviço de identificação distribuída agora. Se inteiros de 64 bits forem transmitidos futuramente, documentar sua representação sem perda de precisão (por exemplo, strings decimais em JSON quando houver consumidores JavaScript).

### 8.3. Contrato de entidade e representação visual

Entidade mínima: ID, transformação (posição, orientação e escala), tipo de primitiva e referência visual. Materiais e aparência não são a fonte da verdade da geometria. O renderizador recebe uma visão da cena; não modifica diretamente o estado lógico.

Exemplo de dados de uma entidade, apenas ilustrativo:

```json
{
  "worldId": "world_001",
  "regionId": "region_000",
  "entityId": "cube_001",
  "primitive": "cube",
  "position": [0.0, 0.5, 4.0],
  "rotationDegrees": [0.0, 0.0, 0.0],
  "scale": [1.0, 1.0, 1.0],
  "visualAssetId": "stone_001"
}
```

O Visual Contract evoluirá para controlar propriedades fixas e liberdade artística. Na POC, a regra essencial é: mudar o material não altera identidade, transformação, geometria ou câmera. Não implementar um sistema completo de restrições nesta fase.

### 8.4. Mundo procedural e persistência futura

O mundo base poderá ser reconstruído a partir de `seed + generatorVersion + parâmetros`, e o estado atual acrescentará alterações persistentes. O gerador deverá ser determinístico dentro de uma versão e ter regras de identidade estável e migração. Seed isolada não garante determinismo entre versões, plataformas ou implementações.

No futuro, alterações como destruir uma árvore, construir um edifício ou modificar uma região serão registradas separadamente da base procedural. Na POC não há gerador nem persistência de alterações; a cena pode estar definida em código ou em configuração mínima.

## 9. Comunicação, recursos visuais e cache

### 9.1. Protocolo inicial

Proposta a refinar na F3: HTTP com JSON para metadados e transferência binária para o recurso. HTTP local é suficiente; não introduzir WebSocket, UDP ou protocolo proprietário sem necessidade. O endereço do servidor deve ser configurável, sem IP fixo no código do jogo.

| Operação proposta | Finalidade |
|---|---|
| `GET /health` | Estado do serviço, versão de protocolo |
| `POST /v1/visual/resolve` | Solicitar/recuperar um recurso por identidade e perfil |
| `GET /v1/assets/{resourceId}` | Transferir a representação compilada |

A URL e os campos definitivos são decisões da F3. Exemplo conceitual de solicitação:

```json
{
  "protocolVersion": 1,
  "worldId": "world_001",
  "sceneId": "sandbox",
  "visualAssetId": "stone_001",
  "quality": "standard"
}
```

Exemplo de resposta bem-sucedida:

```json
{
  "protocolVersion": 1,
  "assetId": "stone_001",
  "assetVersion": 1,
  "resourceId": "stone_001_v1_standard",
  "format": "png",
  "resourceUrl": "/v1/assets/stone_001_v1_standard",
  "cacheHit": true
}
```

Em F3, definir e documentar também estado de processamento, falha, recurso desconhecido, versão incompatível e timeout. Pode-se aguardar a geração dentro de uma requisição executada pelo worker de rede ou utilizar resposta de processamento e polling limitado, conforme a simplicidade e a duração real da inferência. Em qualquer caso, o loop do jogo não aguarda essa operação. Não exigir um sistema de jobs distribuído.

Recomenda-se registrar tamanho, tipo, dimensões e hash do recurso quando necessários à validação. A aplicação deve rejeitar formatos inválidos, payloads excessivos e dados corrompidos, sem deixar de renderizar o fallback. O servidor local não deve aceitar paths arbitrários de arquivos, executar comandos recebidos ou expor diretórios privados. Não enviar credenciais, segredos ou telemetria pessoal desnecessária.

### 9.2. Cache e compartilhamento

A chave de cache deve identificar tudo que modifica o resultado: identidade e versão do recurso, perfil de qualidade, versão do fornecedor/modelo, parâmetros relevantes e versão do formato. O cliente, a câmera e a sessão não compõem a chave se não alteram o conteúdo. Na POC a chave pode ser uma string canônica simples; a evolução poderá usar hash de conteúdo e manifestos.

Fluxo esperado:

1. Cliente A solicita um asset ainda não disponível.
2. Servidor verifica o cache, reserva o processamento daquela chave e gera/carrega o resultado.
3. Cliente B solicita a mesma chave, inclusive enquanto A ainda aguarda.
4. B reutiliza o trabalho em andamento ou o resultado persistido, em vez de iniciar outra geração.
5. Ambos recebem o mesmo conteúdo, com perspectivas independentes.
6. Uma alteração relevante de versão/parâmetros gera uma chave nova; falhas não publicam arquivos incompletos no cache.

Contabilizar separadamente requisições, cache hits, misses, trabalhos efetivamente executados e bytes enviados. O tráfego de distribuição ainda cresce com o número de clientes; compartilhamento de inferência não significa custo total constante.

O cliente poderá manter o recurso carregado em memória para reutilização durante a sessão. Cache persistente no cliente é uma evolução possível, não uma obrigação além do necessário para demonstrar a POC. Fallback estrutural deve existir localmente mesmo sem qualquer cache remoto.

### 9.3. Primeiro experimento neural

Na F3, o fornecedor convencional deverá estar funcional antes de introduzir IA. Na F5, integrar um modelo de inferência preexistente, preferencialmente executado em infraestrutura local, com licença e requisitos documentados.

Experimento mínimo proposto: o servidor recebe/seleciona uma referência de baixa resolução e executa um modelo de reconstrução ou super-resolução para produzir uma textura derivada, que é armazenada e aplicada a um objeto 3D em diferentes ângulos de câmera. Usar a mesma geometria e, quando possível, comparar com uma versão convencional da textura. O modelo, formato, resolução e método definitivos serão escolhidos na F5 de acordo com compatibilidade, licença, memória, custo e capacidade de execução real.

Não treinar um modelo próprio, não exigir geração de vídeo/frame por difusão, não utilizar uma imagem pré-gerada como se fosse uma inferência realizada durante o teste. Registrar identificador e versão do modelo, parâmetros, entrada, saída, tempo de inferência, dispositivo e contadores do servidor. Se o modelo não executar, reportar bloqueio ou resultado parcial; não declarar F5 aprovada.

A textura produzida neste experimento pode exigir tanta memória gráfica quanto a equivalente convencional, ou até mais. Ela é um primeiro recurso visual produzido pela IA, não um codec neural final nem um campo de radiância tridimensional. Reconstrução espacial, relighting, materiais neurais compactos, animações neurais, síntese de frames e consistência entre vistas pertencem às próximas etapas.

## 10. Modo debug e observabilidade

O executável terá duas experiências: modo jogo (exploração) e modo debug (inspeção/telemetria). Na POC, debug pode ser uma sobreposição simples, texto no título da janela ou diagnóstico acessível por comando/tecla, desde que permita observar os resultados sem adicionar um editor complexo. Dear ImGui só será integrado se trouxer benefício proporcional ao esforço.

Indicadores iniciais desejados:

| Indicador | Propósito |
|---|---|
| FPS e frame time (ms) | Referência da fluidez local |
| Modo visual | Estrutural, recurso remoto convencional ou neural |
| Câmera / região | Confirmar navegação e localização lógica |
| Estado do servidor | Disponível, aguardando, erro ou indisponível |
| Estado do recurso | Ausente, solicitado, disponível, inválido ou fallback |
| Cache hit/miss | Verificar reutilização |
| Latência de requisição (ms) | Medir resposta da API; não confundir com input-to-photon |
| Inferências/gerações efetivas | Confirmar trabalho compartilhado no servidor |
| Bytes recebidos | Referência de tráfego |

FPS e tempo de frame podem ser medidos com relógio monotônico. Tempo de requisição inclui processamento e transferência; não deve ser rotulado como RTT puro sem uma medição separada. Uso exato de GPU/VRAM e latência input-to-photon instrumental não são requisitos de Genesis; só reportar métricas que o ambiente consegue medir corretamente.

A edição visual evoluirá posteriormente dentro do jogo: seleção de entidades, alterações de transformações, criação/remoção de objetos, salvamento de cena, materiais, física, personagens, animações, chunks e terreno. Ferramentas de desenvolvimento e permissões de edição não devem permanecer acessíveis indevidamente nas builds comerciais; futuramente haverá separação entre builds de desenvolvimento e release.

## 11. Estrutura do repositório

Estrutura de referência — criar diretórios somente quando houver código/artefato correspondente. Não gerar módulos vazios em antecipação ao ecossistema completo.

```text
neural-game/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── client/
│   ├── CMakeLists.txt
│   ├── src/
│   │   ├── core/           # estado e lógica sem dependência de plataforma
│   │   ├── game/           # game loop e orquestração
│   │   ├── scene/          # entidades, transformações e referências visuais
│   │   ├── platform/       # SDL e adaptações do sistema
│   │   ├── rendering/      # backend gráfico, recursos, fallback
│   │   ├── network/        # transporte assíncrono
│   │   └── debug/          # telemetria / ferramentas de desenvolvimento
│   └── shaders/
├── server/
│   ├── main.py
│   ├── api/
│   ├── providers/          # convencional e neural
│   ├── cache/              # código de cache; dados gerados não versionados
│   └── requirements.txt   # ou configuração equivalente fixada
├── shared/
│   └── protocol/           # documentação, schemas e fixtures quando necessários
├── assets/
│   └── structural/        # recursos mínimos distribuíveis ao cliente
├── tests/
└── docs/
    ├── OVERVIEW.md
    ├── DECISIONS.md
    ├── STATUS.md
    ├── BUILD_AND_RUN.md
    ├── TESTS.md
    └── phases/            # planos e evidências de milestones
```

Pesos de modelos, datasets, referências proprietárias e cache gerado não devem entrar automaticamente no Git nem no pacote do cliente; documentar como obtê-los e suas licenças quando necessários. Não utilizar arquivos secretos reais nos testes; manter configuração de exemplo sem segredos.

Proposta de alvos: biblioteca `game_core` independente, executável `game_client` com implementação de plataforma/renderizador e, quando útil, executável de testes. O servidor Python possui ponto de entrada próprio e não precisa ser compilado junto ao cliente.

## 12. Roadmap da primeira prova de conceito

**F0–F5 são a baseline de Genesis.** Os nomes e esforços das milestones abaixo consolidam a proposta anterior; cada chat de fase poderá detalhar ou reordenar internamente as tarefas, sem alterar o escopo global sem aprovação. Os critérios são metas de validação, não evidências de execução já realizada.

### F0 — Project Foundation

**Objetivo:** criar o projeto C++ nativo do zero, com build reproduzível e uma separação mínima de plataforma.  
**Dependência:** nenhuma.  
**Escopo:** repositório, dependências, CMake, primeiro executável. Não implementar servidor, câmera, engine, física ou editor completo.

| Milestone | Entrega | Esforço assistido por IA |
|---|---|---:|
| M0.1 | Repositório e estrutura C++/CMake; documentação inicial | 30–45 min |
| M0.2 | Configuração e verificação das dependências gráficas/matemáticas | 30–45 min |
| M0.3 | Abstração mínima de plataforma e fronteira do núcleo | 30–60 min |
| M0.4 | Primeiro executável compilado, execução e instruções | 30 min |
| **Total** | **Fundação compilável** | **2–3 h** |

**Gate G0:** um clone limpo segue as instruções e compila no ambiente Windows definido; primeiro executável inicia e encerra corretamente; dependências e versões registradas; nenhum código específico do SO introduzido desnecessariamente no núcleo. A configuração de toolchain e backend pode ser o maior risco desta fase.

### F1 — Structural World / Game Loop

**Objetivo:** cenário tridimensional navegável sem servidor.  
**Dependência:** F0 aprovada.

| Milestone | Entrega | Esforço |
|---|---|---:|
| M1.1 | Janela e inicialização gráfica, pipeline mínimo | 30–60 min |
| M1.2 | Game loop, eventos, delta time e encerramento | 30 min |
| M1.3 | Plano, cubo, esfera/cilindro e teste de profundidade | 1–2 h |
| M1.4 | Câmera em perspectiva e matrizes | 30–45 min |
| M1.5 | Navegação por setas e verificação manual | 30–45 min |
| **Total** | **Primeiro cenário funcional** | **3–5 h** |

**Gate G1:** janela apresenta objetos reconhecíveis com profundidade; navegação ocorre com velocidade independente de FPS dentro das condições testadas; entrada e câmera não dependem de rede; fechar e reabrir funciona; falhas de inicialização possuem diagnóstico. Nenhum personagem, física ou colisão.

### F2 — World & Visual Contracts

**Objetivo:** separar estrutura e aparência e reservar os contratos que permitem evolução para mundo massivo.  
**Dependência:** F1 aprovada.

| Milestone | Entrega | Esforço |
|---|---|---:|
| M2.1 | Identidade de mundo, região, entidades e referências visuais | 30 min |
| M2.2 | Contrato de coordenadas globais/locais e convenções espaciais | 30–60 min |
| M2.3 | Contrato entre cena e renderização/representação visual | 30–60 min |
| M2.4 | Visual Resource Manager mínimo e fallback local | 30–60 min |
| M2.5 | Alternância entre aparência estrutural e material aplicado | 30 min |
| **Total** | **Abstração visual e espacial mínima** | **2,5–4 h** |

**Gate G2:** alternar a aparência não modifica IDs, posição, geometria, transformação ou estado da câmera; recurso ausente não impede renderização; convenções espaciais e identidades documentadas; nenhuma implementação prematura de chunks ou geração procedural.

### F3 — Visual Server / Client-Server Integration

**Objetivo:** fornecer e aplicar um recurso visual remoto sem bloquear o jogo.  
**Dependência:** F2 aprovada.

| Milestone | Entrega | Esforço |
|---|---|---:|
| M3.1 | Servidor Python/FastAPI e API local | 30–45 min |
| M3.2 | Protocolo versionado, mensagens e tratamento de erros | 30–45 min |
| M3.3 | Cliente HTTP assíncrono e entrega de resultados | 45–90 min |
| M3.4 | Recebimento, validação e aplicação do recurso visual | 45–75 min |
| M3.5 | Cache do servidor e chave compartilhável | 30–45 min |
| **Total** | **Cliente e servidor integrados** | **3–5 h** |

**Gate G3:** o material convencional é servido pela API e aplicado no cliente; rede não bloqueia a navegação; recurso inválido/falha de servidor retorna ao fallback; versão e endereço configuráveis; após primeira geração/carregamento, solicitação repetida reutiliza o cache. Documentar como executar cliente e servidor separadamente.

### F4 — Shared Visual Processing & Latency

**Objetivo:** validar reuso de processamento e independência do loop local.  
**Dependência:** F3 aprovada.

| Milestone | Entrega | Esforço |
|---|---|---:|
| M4.1 | Execução simultânea de dois clientes com câmeras independentes | 30 min |
| M4.2 | Compartilhamento/deduplicação do mesmo recurso | 30 min |
| M4.3 | Simulação de atraso, indisponibilidade e recuperação | 30–60 min |
| M4.4 | Telemetria de FPS, frame time, requisição e cache no debug | 30–60 min |
| **Total** | **Processamento visual compartilhado** | **2–3 h** |

**Gate G4:** em cache frio, duas solicitações iguais (incluindo sobreposição concorrente) executam apenas uma produção/carregamento de origem; os clientes recebem a mesma representação e preservam estado/câmera independentes. Em teste com atraso artificial de, por exemplo, 200 ms e 500 ms na resposta, e em indisponibilidade do serviço, a câmera continua navegável; o fallback mantém o cenário visível. Confirmar recuperação sem reiniciar quando viável. Registrar os números de execuções e tempos medidos. Atraso artificial no servidor não é um teste completo de rede WAN.

**Checkpoint:** F0–F4 constituem a POC arquitetural, ainda sem comprovação da integração de IA real. Os dois clientes não constituem multiplayer de gameplay.

### F5 — First Neural Visual Processing

**Objetivo:** executar inferência de IA real no servidor, distribuir o resultado e reaproveitá-lo.  
**Dependência:** F4 aprovada.

| Milestone | Entrega | Esforço |
|---|---|---:|
| M5.1 | Interface substituível de fornecedor neural | 30 min |
| M5.2 | Seleção e integração de modelo existente | 1–3 h |
| M5.3 | Processamento, armazenamento e distribuição de recurso gerado | 30–60 min |
| M5.4 | Testes de compartilhamento e avaliação visual/computacional inicial | 1–1,5 h |
| **Total** | **Primeiro experimento neural** | **3–6 h** |

**Gate G5:** uma inferência real registrada produz o recurso consumido pelo cliente; dois clientes recebem o resultado da mesma execução; modelo e fontes privadas não são necessários no cliente; alternância de aparência mantém a estrutura; fallback continua funcionando; desempenho, tamanho dos recursos e limitações são registrados sem confundir qualidade visual com eficiência comprovada. Licença, versão do modelo, ambiente e método de reprodução documentados.

**Entrega Genesis:** jogo mínimo navegável, infraestrutura visual integrada e experimento neural compartilhado. É o berço do jogo futuro, não uma engine comercial nem um MMO funcional.

## 13. Orçamento inicial de esforço

| Fase | Milestones | Mínimo | Máximo |
|---|---:|---:|---:|
| F0 — Fundação | 4 | 2 h | 3 h |
| F1 — Mundo estrutural | 5 | 3 h | 5 h |
| F2 — Contratos espaciais e visuais | 5 | 2,5 h | 4 h |
| F3 — Servidor visual | 5 | 3 h | 5 h |
| F4 — Compartilhamento e latência | 4 | 2 h | 3 h |
| F5 — Primeiro experimento neural | 4 | 3 h | 6 h |
| **Genesis completa** | **27** | **15,5 h** | **26 h** |

| Marco | Base | Com reserva técnica de 30% |
|---|---:|---:|
| POC arquitetural, F0–F4 | 12,5–20 h | 16,25–26 h |
| POC com IA, F0–F5 | 15,5–26 h | 20,15–33,8 h (aprox. 20–34 h) |

Estimativas agressivas de prototipagem assistida por IA, assumindo uma pessoa desenvolvedora, agentes de código, ambiente de build funcional, bibliotecas compatíveis, ausência de treinamento próprio e escopo estritamente mínimo. Não são promessas de execução. Podem ser excedidas se houver dificuldades de shaders, backend gráfico, toolchain, integração neural, driver, rede ou dependências. A reserva não é tempo obrigatório.

Registrar separadamente horas humanas efetivas (planejamento, execução acompanhada, revisão, testes), tempo de agente/execução automatizada, tempo de inferência, espera de downloads/builds e despesas externas. Evitar somar períodos paralelos como se fossem trabalho humano sequencial. Ao final de cada fase, recalibrar o orçamento das restantes com evidências.

Infraestrutura inicialmente doméstica/local, sem contratação obrigatória de servidores. Equipamentos anteriormente discutidos (confirmar disponibilidade atual): Alienware com RTX 4050 de 6 GB como candidato a inferência; Xeon com GTX 1070 de 8 GB como candidato a servidor/cliente de teste; RX 6500 XT de 4 GB e Dell Vostro como possíveis clientes. A capacidade de cada GPU para um modelo específico só será conhecida após teste. Se necessário, executar modelo leve em CPU no primeiro experimento, documentando o custo. Não comprar hardware antes de identificar um gargalo mensurado.

Custos de assinatura de agentes, APIs externas (se autorizadas), energia, hardware, portabilidade e infraestrutura comercial não foram incluídos. O projeto não depende obrigatoriamente de serviços pagos de IA.

## 14. Estratégia de testes e critérios finais de Genesis

| Teste | Evidência de sucesso |
|---|---|
| T01 — Build limpo | Comandos reais, resultado de compilação e execução documentados |
| T02 — Renderização 3D | Cena visível, profundidade correta, câmera em perspectiva |
| T03 — Navegação local | Setas funcionais com servidor desligado; eventos e fechamento corretos |
| T04 — Independência estrutural | IDs/transformações/câmera iguais antes/depois de trocar aparência |
| T05 — Contrato remoto | Requisição válida, resposta, recurso recebido e aplicado; incompatibilidade tratada |
| T06 — Cache quente | Requisição repetida sem nova produção do mesmo recurso |
| T07 — Cache frio concorrente | Dois clientes com a mesma chave, uma produção efetiva, resultados iguais |
| T08 — Atraso de resposta | Câmera continua respondendo com atraso artificial do servidor |
| T09 — Indisponibilidade e recuperação | Fallback estrutural sem congelamento; recuperação documentada |
| T10 — Recurso inválido | Erro tratado sem crash ou bloqueio do game loop |
| T11 — Inferência real | Logs/metadados do modelo, entrada e saída; resultado integrado ao cliente |
| T12 — Isolamento de IP | Inspeção do pacote cliente confirma ausência de pesos/modelo e fontes privadas designados |
| T13 — Independência das sessões | A navegação de um cliente não muda câmera/estado do outro |
| T14 — Reprodutibilidade | README, dependências fixadas, comandos, ambiente e limitações atualizados |

Testes manuais de cenário são aceitáveis nesta POC; automatizar contratos, cache e lógica pura quando isso reduzir regressões com baixo custo. Não exigir infraestrutura de QA comercial. Não declarar métricas ou testes como aprovados sem execução/evidência; distinguir testes automatizados de observações manuais.

Para comparar tempos, usar a mesma cena, resolução, hardware, trajetórias de câmera e configurações. Registrar se o cache está frio/quente e se o modelo executou em GPU/CPU. Medir frame time, variação de frame time, tempo de requisição, tempo de inferência, tamanho e contagem de recursos e trabalhos remotos. A observação de câmera fluida é evidência qualitativa, não medição completa de latência entre entrada física e emissão de luz pelo monitor.

Estados finais possíveis para cada hipótese: validada no escopo, parcialmente validada, refutada, inconclusiva ou não testada. Um resultado negativo é útil e não deve ser escondido. Uma POC tecnicamente funcional não significa viabilidade econômica, qualidade AAA, redução de hardware ou adoção em massa por estúdios.

## 15. Evolução do jogo após Genesis

A sequência abaixo é o roadmap conceitual acordado. Não deve ser antecipada durante F0–F5. Cada fase receberá seu próprio planejamento, milestones e critérios quando chegar sua vez. A ordem poderá ser revisada por dependências reais, preservando o objetivo de construir o jogo e não uma engine genérica.

### Ciclo 1 — Fundação jogável

| Fase | Objetivo e escopo preliminar | Esforço inicial |
|---|---|---:|
| F6 — Player | Personagem controlável representado inicialmente por uma cápsula/primitiva; câmera desacoplada; comandos e movimento | 3–6 h |
| F7 — Physics | Gravidade, colisões com o cenário, controlador físico básico, chão e salto se pertinente | 4–8 h |
| F8 — Chunks | Dividir o mundo, carregar/descarregar regiões locais, preservar identidades e transições | 5–10 h |
| F9 — Debug Editor | Selecionar, criar, remover e transformar objetos dentro do jogo; inspeção visual | 4–8 h |
| F10 — Scene Persistence | Salvar e carregar cena, estado de edição e referências visuais | 3–6 h |
| **Total** | **Estimativa preliminar adicional, sem reserva** | **19–38 h** |

Essas faixas são agressivas e cobrem apenas implementações mínimas, não sistemas de produção. Rapier não é a escolha consolidada para o cliente C++; a biblioteca de física será selecionada em F7 considerando compatibilidade, licença e plataformas, ou implementada de modo mínimo se isso for suficiente.

### Ciclo 2 — Mundo massivo e expansível

| Fase | Direção |
|---|---|
| F11 | Geração procedural determinística com seed e versão |
| F12 | Terreno, elevação e representação espacial |
| F13 | Biomas, distribuição de vegetação, construções e outros elementos |
| F14 | Coordenadas de larga escala, precisão, origem flutuante/local e topologia do mundo |
| F15 | Streaming preditivo estrutural/visual e orçamento de memória |
| F16 | Persistência das alterações sobre o mundo base |

A escolha de topologia e estratégia de coordenadas poderá ser antecipada antes de F8/F11 se for necessária para impedir retrabalho. Escala planetária significa validar limites de coordenadas e memória, não materializar toda a superfície em RAM. A geração procedural deve ser sob demanda, com identidades estáveis e diferenças persistentes. A visão de expansão ilimitada não constitui promessa de infinitude física ou computacional.

### Ciclo 3 — Multiplayer real

| Fase | Direção |
|---|---|
| F17 | Game Server separado do Visual Server; contrato de sessão e estado autoritativo inicial |
| F18 | Sincronização de jogadores, snapshots e interpolação |
| F19 | Previsão local e reconciliação de estado |
| F20 | Área de interesse, visibilidade autorizada e gerenciamento de relevância |
| F21 | Validação autoritativa ampliada das ações e modelo de ameaças multiplayer |
| F22 | Distribuição de regiões, transferência de autoridade e persistência entre servidores |

A autoridade mínima deve existir desde F17, não apenas em F21. Antes de abrir testes públicos, introduzir autenticação, autorização, integridade, isolamento de sessões, rate limits e controles contra abuso de acordo com o modelo de ameaças. Não transmitir entidades ocultas a clientes sem direito de conhecê-las. Não utilizar o cache visual como mecanismo de autoridade de gameplay.

### Ciclo 4 — Identidade visual e mecânicas de fantasia

| Fase | Direção |
|---|---|
| F23 | Character Sheets e referências de identidade visual |
| F24 | Esqueletos, animação, retargeting e biblioteca de movimentos |
| F25 | Personagens neurais e integração com movimentos |
| F26 | Construções, objetos, ambientes e materiais neurais |
| F27 | Iluminação, atmosfera, composição e consistência visual |
| F28 | Mecânicas e identidade do jogo de fantasia |

As fases são identificadores de planejamento, não exigência de implementar F28 apenas depois de todo o trabalho visual. O primeiro ciclo de mecânicas concretas pode ser antecipado quando necessário para validar interações reais. A portabilidade será testada incrementalmente quando houver executáveis estáveis, com uma fase específica por plataforma quando fizer sentido. Não há orçamento consolidado para F11 em diante.

## 16. Arquitetura de longo prazo — conceitos preservados para pesquisa

Os conceitos desta seção são oportunidades e requisitos de direção, não entregáveis de Genesis. Eles devem voltar a ser avaliados nos chats de fase apropriados.

### 16.1. Personagens e animações

Separar física, estrutura anatômica e representação visual. O personagem poderá usar geometria simplificada e esqueleto como fonte de poses; sua aparência será derivada de referências aprovadas. Character Sheets podem incluir vistas frontal, lateral, traseira e oblíqua, poses, expressões, ações e detalhes. Referências adicionais poderão ser exigidas quando a reconstrução de partes oclusas ou anatomia for ambígua.

O Motion System deverá controlar andar, correr, pular, aterrissar, gestos, expressões e ações específicas. Uma biblioteca reutilizável de animações e retargeting permitirá compartilhar movimentos entre esqueletos compatíveis. Cinemática inversa, blending, máscaras de articulações e movimentos procedurais serão estudados quando necessários. Text-to-motion, image-to-motion e video-to-motion poderão gerar clips estruturados durante desenvolvimento. IA visual não decide se uma ação é permitida, sua trajetória física ou seu resultado mecânico.

Um futuro compilador de personagens poderá converter referências em representações animáveis. Um modelo base reutilizável com perfis, embeddings, adapters ou fine-tuning por jogo/asset é uma direção de pesquisa; treinamento completo por jogo não será obrigatório por princípio. A reconstrução pode necessitar especialização. Preferir processamento pesado na criação/compilação quando isso beneficiar o runtime.

### 16.2. Assets, materiais e renderização híbrida

Representações candidatas: malhas convencionais/low-poly, texturas comprimidas, materiais neurais, campos de radiância, Gaussian Splatting (inclusive animável), representações latentes e redes compactas condicionadas por geometria. Nenhuma técnica é obrigatória nem demonstrada como mais barata para este jogo.

Futuros buffers de condicionamento poderão incluir profundidade, normais, IDs de entidade/material, semântica, movimento, iluminação e memória temporal. A IA deve respeitar posição, silhueta relevante, estado e identidade. Separar albedo, materiais, normais, rugosidade e iluminação quando possível, para permitir relighting. Reprojeção temporal e reconstrução incremental podem reutilizar dados entre frames; oclusões, regiões recém-reveladas, transparências e objetos dinâmicos exigem tratamento específico.

Usar prioridade de renderização por distância, visibilidade e importância para a jogabilidade (sem revelar informações ocultas). LOD, culling, renderização progressiva e orçamento de frame podem combinar caminhos convencionais e neurais. UI e textos devem manter precisão convencional. A qualidade adaptativa deve preservar a legibilidade dos elementos que afetam o gameplay.

### 16.3. Chunks, mundo aberto e armazenamento visual

Chunks continuam necessárias para limitar memória e simulação. A arquitetura poderá separar dados lógicos, estruturais e visuais com políticas de carregamento distintas. Chunks podem referenciar assets compartilhados, em vez de duplicar todos os materiais/representações. Um futuro grafo de dependências, hashes e versões permitirá deduplicação, atualização incremental e cache entre regiões.

Carregamento preditivo poderá usar direção, velocidade, campo de visão, rotas e eventos prováveis (porta, viagem, missão), com prioridades e limites. A representação visual deverá ser consistente quando um jogador retornar à mesma região. Objetos alterados ou destruídos devem ter seu estado persistido e aparência coerente com a estrutura. Seed não substitui persistência de alterações.

### 16.4. Infraestrutura visual distribuída

O servidor visual poderá processar representações independentes da câmera e distribuí-las para múltiplos jogadores ou sessões. Recursos estáticos e iluminação reutilizável são candidatos a cache persistente/regional; elementos dependentes de perspectiva e eventos individuais podem exigir processamento local ou separado.

No multiplayer, os servidores de gameplay/world serão responsáveis por posição definitiva, ações, inventário, combate, economia e alterações persistentes. A rede visual não deve bloquear a rede de gameplay. Poderão existir frequências e prioridades diferentes para simulação, snapshots, recursos visuais e prefetch. Cache visual nunca deve fornecer dados secretos de gameplay.

Três perfis de distribuição a investigar: execução local; híbrida (representação visual remota, perspectiva local); e cloud (imagem final remota, opcional). Cloud gaming tradicional executa sessões individuais em infraestrutura generalista reutilizável entre jogos. Nosso servidor será inicialmente especializado no jogo, com processamento por conteúdo compartilhável; GPUs físicas poderão ser compartilhadas entre produtos somente se houver demanda futura. Não assumir que custo por jogador desaparece: tráfego, armazenamento, cache misses, processamento dinâmico, segurança e operação permanecem.

### 16.5. Codec, compilador e ecossistema futuro

Um compilador de conteúdo poderá converter Character/Environment/Motion/Material Sheets, modelos e referências em recursos otimizados para diferentes dispositivos. Um codec visual poderá codificar representações espaciais compactas, com reconstrução progressiva. O renderizador poderá selecionar a representação adequada e degradar para uma convencional quando qualidade, confiança ou capacidade do dispositivo forem insuficientes.

Possíveis componentes extraíveis: Game Runtime/Engine, Neural Renderer, Neural Compiler, Neural Motion, Neural Studio (editor), Neural Cloud, Neural Stream, Visual Codec e ferramentas de proteção de conteúdo. Nomes são provisórios. Não desenvolver esses produtos separadamente antes de validar sua utilidade no jogo. Integrações com Unreal, Unity, Godot ou outras engines são possibilidades comerciais posteriores, não requisitos atuais.

### 16.6. Segurança, propriedade intelectual e preservação

A principal proteção é manter fontes, datasets, modelos proprietários, conteúdo não lançado e algoritmos privados no servidor. Qualquer representação que o cliente receba, inclusive dados em cache ou descriptografados em memória, pode em princípio ser capturada. Mecânicas locais e runtime distribuído são analisáveis. Não prometer imunidade a decompilação, pirataria ou engenharia reversa.

Futuras medidas: autenticação, autorização por recurso e jogo, assinaturas/integridade, controle de versões, transporte protegido, políticas de cache e modelo de ameaças. Criptografia e ofuscação são barreiras complementares, não substitutos do isolamento. Existe um compromisso entre cache offline, menor latência e maior exposição de conteúdo. A arquitetura deverá permitir política de preservação/versão offline no encerramento de serviços quando viável, sem tornar essa conversão requisito de Genesis.

## 17. Método de desenvolvimento por chats e milestones

### 17.1. Organização do projeto no ChatGPT

Criar um Projeto próprio. Adicionar este overview aos arquivos de referência do projeto. Manter um chat por fase, com nomes consistentes:

| Chat | Finalidade |
|---|---|
| `00 — Controle Geral / Roadmap` (opcional) | Decisões transversais, estado consolidado, mudanças de escopo |
| `F0 — Project Foundation` | Planejamento e execução acompanhada de M0.1–M0.4 |
| `F1 — Structural World` | M1.1–M1.5 |
| `F2 — World & Visual Contracts` | M2.1–M2.5 |
| `F3 — Visual Server` | M3.1–M3.5 |
| `F4 — Shared Visual Processing & Latency` | M4.1–M4.4 |
| `F5 — First Neural Visual Processing` | M5.1–M5.4 |
| `F6+ — fases subsequentes` | Abrir somente conforme avanço e aprovação das anteriores |

A continuidade não deve depender de lembrar conversas automaticamente. O overview, as decisões, o estado do repositório e o handoff da fase anterior são a fonte explícita de contexto. Se o estado real do código divergir do documento, registrar a diferença, investigar e atualizar após revisão.

### 17.2. Fluxo obrigatório de uma fase

```text
Início do chat da fase
  → carregar overview + status + decisões + handoff anterior
  → verificar o estado real do repositório e dependências
  → detalhar escopo, milestones, esforço e critérios da fase
  → planejar a próxima milestone pendente
  → gerar um prompt de execução para essa milestone
  → executar o prompt no agente de programação (fora deste fluxo de planejamento)
  → usuário traz o feedback real da execução
  → revisar alterações, testes, evidências, desvios e riscos
  → APROVAR / SOLICITAR CORREÇÃO / BLOQUEAR
  → se necessário: prompt de correção + novo feedback + revisão
  → atualizar status e decisões
  → próxima milestone
  → gate da fase e handoff para a próxima
```

O chat de fase atua como planejador, arquiteto, gerador de prompts e revisor. O agente de código é o executor. Não assumir acesso ao código, terminal ou resultados do agente se não foram fornecidos. Caso o chat tenha acesso autorizado ao repositório, poderá verificar as evidências diretamente; caso contrário, solicitar somente os trechos/logs indispensáveis.

Uma milestone por execução, salvo correção pequena aprovada. O usuário decide quando iniciar a próxima. Não avançar automaticamente, não antecipar a fase seguinte e não transformar problemas fora de escopo em funcionalidades adicionais. Uma execução que apenas gerou código não é automaticamente concluída; é preciso verificar os critérios de aceitação.

### 17.3. Template para abrir cada chat de fase

Copiar para um novo chat dentro do projeto, substituindo os campos:

```text
Este chat é exclusivo da Fase [F# — nome] do projeto Neural Game.
Use o Overview e as especificações gerais como referência global, além do STATUS,
DECISIONS e handoff da fase anterior quando disponíveis.

Objetivo: [objetivo da fase].
Estado atual do repositório: [branch/commit, estrutura e resultado da fase anterior].

1. Revise as dependências e os limites do escopo desta fase.
2. Detalhe as milestones, entregáveis, critérios de aceitação, testes, dependências,
   riscos e esforço de desenvolvimento assistido por IA.
3. Identifique o gate de encerramento da fase.
4. Não implemente funcionalidades futuras nem redesenhe a arquitetura sem justificativa.
5. Gere prompts de execução individualmente, somente quando eu solicitar a milestone.
6. Após cada execução, avalie meu feedback e produza um parecer e, se necessário,
   um prompt de correção. Não avance antes da aprovação.
7. Ao encerrar a fase, produza um handoff objetivo e atualize o estado consolidado.

Se faltar informação sobre código ou resultados, não invente; diferencie proposta,
observação, teste executado e hipótese ainda não comprovada.
```

### 17.4. Template de especificação de milestone

| Campo | Conteúdo esperado |
|---|---|
| ID e título | Ex.: M1.3 — Primitivas tridimensionais |
| Objetivo | Um resultado verificável |
| Dependências | Milestones aprovadas, ferramentas e informações necessárias |
| Escopo | O que implementar/alterar |
| Fora de escopo | O que preservar e não iniciar |
| Restrições | Arquitetura, portabilidade, segurança e compatibilidade |
| Entregáveis | Código, documentação e evidências relevantes |
| Critérios de aceitação | Condições verificáveis, sem prometer resultados inexistentes |
| Testes | Comandos e verificações manuais/automatizadas previstos |
| Estimativa | Faixa de esforço humano assistido por IA |
| Riscos | Bloqueios previsíveis e estratégia de recuperação |

### 17.5. Template de prompt de execução para o agente de código

```text
# EXECUÇÃO — [F# / M# — Título]

## Contexto
Projeto C++ game-first, fantasia multiplayer de mundo aberto massivo no futuro.
A POC e as fases são incrementais. Consulte docs/OVERVIEW.md, DECISIONS.md,
STATUS.md e os arquivos reais pertinentes. Respeite o estado atual do repositório.

## Objetivo desta milestone
[Resultado verificável]

## Pré-condições
[Milestones aprovadas, dependências, ambiente, branch/commit]
Antes de alterar, inspecione o estado atual, identifique conflitos e preserve
alterações existentes do usuário. Não apague nem reverta trabalho não relacionado.

## Implementação autorizada
[Tarefas específicas, interfaces, comportamento esperado e arquivos relevantes]

## Restrições / fora de escopo
[Não antecipar funcionalidades futuras, não adicionar engine de terceiros,
 não introduzir dependências ou mudanças arquiteturais sem necessidade demonstrada,
 preservar portabilidade, fallback e contratos já aprovados]

## Critérios de aceitação
[Condições verificáveis]

## Testes
[Comandos reais a executar, cenários e regressões pertinentes]
Se um teste não puder ser executado, informe o motivo. Não simule resultados.

## Entrega e feedback obrigatório
- Resumo do que foi implementado e o que não foi.
- Arquivos criados/modificados/removidos, com finalidade.
- Decisões técnicas e dependências adicionadas (versão/licença quando pertinente).
- Comandos de build/teste executados e resultados reais.
- Evidências de cada critério de aceitação, incluindo testes manuais pendentes.
- Limitações, bloqueios, regressões e diferenças em relação ao prompt.
- Como reproduzir a execução e o teste.
- Atualizações de documentação/status pertinentes.
- Branch/commit ou estado do diff, se disponível; não publicar/push sem autorização.

Não iniciar a próxima milestone. Não declarar aprovação final em nome do revisor.
```

### 17.6. Feedback de cada execução

Ao retornar do agente de código, colar o relatório no chat da fase. Pode ser o feedback bruto do agente, logs e capturas, ou utilizar este formato:

```text
Fase/Milestone: [F# / M#]
Tentativa: [n]
Agente/modelo utilizado: [opcional]
Branch/commit/diff: [se disponível]
Tempo humano efetivo: [h/min]
Tempo automatizado/inferência/espera: [se disponível]

Implementação relatada:
[Resumo]

Arquivos e decisões:
[Lista]

Build e testes executados:
[Comandos, saídas reais, resultados]

Verificações manuais que realizei:
[Observações, capturas, comportamento]

Critérios atendidos / não atendidos:
[Detalhes]

Bloqueios, erros ou desvios:
[Detalhes]
```

### 17.7. Parecer do revisor e correções

O chat da fase deve analisar o feedback em relação ao objetivo e aos critérios, distinguindo resultados confirmados pelo usuário, resultados relatados pelo agente, inferências do revisor e testes não executados. Utilizar a seguinte estrutura de parecer:

```text
Milestone: [ID]
Parecer: APROVADA | CORREÇÃO NECESSÁRIA | BLOQUEADA | EM VALIDAÇÃO

- Critérios de aceitação: [atendido / não atendido / não verificado + evidência]
- Regressões e desvios: [constatações]
- Avaliação arquitetural: [aderência aos contratos e escopo]
- Testes pendentes: [se houver]
- Ajustes obrigatórios: [se houver]
- Melhorias não bloqueantes: [registrar para futuro, sem ampliar a milestone]
- Próxima ação: [correção, teste, ou encerramento após aprovação]
```

Se for necessária correção, gerar prompt específico com o mesmo ID e nova tentativa (`M1.3 — Correção 01`), descrevendo somente o problema, o resultado esperado e testes de regressão. Preservar os resultados corretos da tentativa anterior. Nunca marcar aprovado apenas porque não há logs de erro; critérios não verificados permanecem pendentes.

### 17.8. Estados de controle

| Estado | Significado |
|---|---|
| PENDENTE | Não iniciada |
| PLANEJADA | Escopo e critérios definidos |
| EM EXECUÇÃO | Prompt encaminhado ao agente |
| EM VALIDAÇÃO | Feedback recebido; revisão/testes em andamento |
| CORREÇÃO NECESSÁRIA | Critério falhou ou existe desvio bloqueante |
| BLOQUEADA | Dependência ou impedimento que não pode ser resolvido no escopo atual |
| APROVADA | Critérios atendidos com evidências suficientes e aprovação do usuário |

O gate de uma fase só encerra após as milestones obrigatórias aprovadas e testes integrados da fase. Uma restrição aceita deve ser registrada expressamente, não escondida como sucesso total. Se uma hipótese científica falhar, o gate pode concluir que a pesquisa precisa mudar de abordagem sem falsificar aprovação técnica.

### 17.9. Handoff entre chats

Ao final de cada fase, criar um resumo curto e suficiente para o chat seguinte. Registrar no repositório e fornecer como contexto explícito no novo chat:

```text
# HANDOFF — F# [nome]
Versão do overview: [revisão]
Branch/commit ou referência do estado validado: [valor]
Status da fase: [aprovada / bloqueada / encerrada com restrições]
Milestones: [ID — status — evidência principal]

Implementação entregue:
[componentes, paths e comportamento]

Contratos/decisões consolidados:
[interfaces, formatos, dependências, configurações e justificativas]

Comandos para compilar/executar/testar:
[comandos reais]

Resultados do gate:
[critério → evidência / limitação]

Esforço previsto x realizado:
[faixas e horas reais conhecidas]

Pendências e riscos:
[o que ficou fora do escopo, problemas abertos, testes futuros]

Próxima fase:
[objetivo, dependências e primeira milestone a planejar]
```

## 18. Gestão de contexto, decisões e documentação

Manter fontes de verdade simples, preferencialmente versionadas no Git:

| Arquivo | Conteúdo |
|---|---|
| `docs/OVERVIEW.md` | Este documento, visão, escopo e roadmap aprovados |
| `docs/DECISIONS.md` | Decisões arquiteturais com ID, contexto, escolha, justificativa e consequências |
| `docs/STATUS.md` | Fase atual, milestones, gates, esforço real, bloqueios e última referência do código |
| `docs/BUILD_AND_RUN.md` | Ambiente, dependências, build, execução e configuração |
| `docs/TESTS.md` | Comandos, cenários, resultados e limitações de testes |
| `docs/phases/F0.md` etc. | Plano de fase, milestones, feedbacks relevantes, gates e handoff |

O overview não deve receber alterações acidentais a cada execução. Mudanças em requisitos ou decisões transversais devem ser propostas, aprovadas e versionadas. Ajustes locais são registrados no plano da fase e nas decisões quando pertinentes. Manter dependências e comandos atualizados à medida que são implementados.

Formato simples de decisão arquitetural:

```text
ADR-001 — [título]
Status: proposta | aceita | substituída
Contexto: [problema]
Decisão: [escolha]
Alternativas: [quando relevantes]
Motivo e consequências: [trade-offs]
Fase/milestone: [ID]
```

Não confundir documentação planejada com código existente. No início do projeto, todos os estados são pendentes, nenhum gate foi executado e não há benchmark real.

## 19. Instruções permanentes sugeridas para o Projeto no ChatGPT

Este bloco pode ser copiado para as instruções do Projeto (além de anexar o overview):

```text
Você atua como arquiteto, planejador de milestones, gerador de prompts para agentes
de programação e revisor técnico do Neural Game. Utilize o Overview do projeto
como referência de visão, escopo, arquitetura e roadmap, e os documentos STATUS,
DECISIONS e handoff como referência de continuidade e estado real do código.

O objetivo é construir um jogo próprio de fantasia multiplayer em mundo aberto
de escala planetária, começando por uma POC mínima em C++, game-first,
platform-agnostic, structural-first, neural-ready e local-first. Não construir
uma engine generalista, não reutilizar o jogo de plataforma anterior como
dependência e não antecipar funcionalidades futuras. A engine poderá emergir do jogo.

Trabalhe em um chat por fase. Detalhe milestones verificáveis, esforço humano
assistido por IA, critérios de aceitação, testes e dependências. Gere prompts de
execução individualmente quando solicitado. Após cada execução, avalie o feedback
real, solicite correções específicas se necessário e aguarde a aprovação antes
de passar à próxima milestone. Ao encerrar a fase, produza um handoff e registre
decisões, testes, resultados, bloqueios e esforço real.

Preserve a portabilidade do núcleo C++, a separação entre estrutura e aparência,
e a independência do game loop em relação ao servidor visual. Não prometa ganhos
de FPS, custo, proteção intelectual, suporte a consoles ou hipóteses científicas
sem evidências. Não invente arquivos, testes, acesso a código ou resultados.
Priorize soluções mínimas e evolutivas, documente trade-offs e peça autorização
para mudanças de escopo ou arquitetura relevantes. Responda em português do Brasil.
```

## 20. Estado inicial e decisões em aberto

| Item | Situação inicial |
|---|---|
| F0–F5 | Pendentes; planejamento de referência criado |
| F6–F10 | Planejadas conceitualmente; sem implementação |
| F11–F28 | Roadmap de longo prazo; escopo/estimativas a refinar |
| Repositório novo | Ainda não inspecionado/criado neste trabalho |
| Primeiro build | Não executado |
| Servidor visual | Não implementado |
| Modelo neural | Não selecionado nem executado |
| Benchmarks | Não realizados |
| Portabilidade real | Não verificada |
| Segurança e economia | Hipóteses a medir |

Decisões que serão tomadas nas fases pertinentes: nome definitivo do jogo; toolchain e versões da stack (F0); convenções espaciais e controles (F1/F2); detalhes do protocolo e formato de recursos (F3); método de teste de rede/telemetria (F4); modelo neural, licença e backend de inferência (F5); biblioteca de física (F7); tamanho e organização de chunks/topologia (F8 e ciclo 2); perspectiva, gênero específico de fantasia, mecânicas e identidade artística; licenciamento, publicação e infraestrutura multiplayer em produção. Nenhuma dessas decisões deve ser preenchida com suposições tratadas como fatos.

## 21. Próxima ação

Abrir o chat **F0 — Project Foundation**, anexar/consultar este overview e iniciar pelo detalhamento das quatro milestones de fundação. A primeira execução deverá se limitar a M0.1 após aprovação do planejamento da fase. Não criar o servidor, o personagem, os chunks ou o modelo neural durante F0.

O primeiro marco de sucesso será simples: **uma janela 3D navegável em C++, com aparência desacoplada, capaz de receber recursos de um servidor visual sem interromper a navegação; posteriormente, na própria POC, dois clientes reutilizarão um recurso produzido por IA real.** A partir dessa base, o jogo evoluirá com personagem, física, chunks, editor e mundo persistente.

---

**Fim do overview — revisão 1.0.**
