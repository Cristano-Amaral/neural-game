# Neural Game — instruções do projeto

## Produto e escopo

- Construa um jogo próprio de fantasia em C++, começando pela POC Genesis. Trabalhe do zero, sem engine de terceiros ou dependência do experimento anterior.
- Use `docs/OVERVIEW.md` como referência de escopo, princípios e roadmap. Consulte `docs/STATUS.md`, a decisão técnica aplicável e o plano da fase antes de editar. Leia apenas as seções necessárias para a tarefa. Considere o código e os logs a evidência do estado real. Registre divergências e peça decisão quando afetarem escopo ou arquitetura.
- Execute somente a milestone solicitada e autorizada. Entregue alterações pequenas, compiláveis e verificáveis. A aprovação pertence ao responsável pelo projeto após revisão das evidências.
- A F0 cobre a fundação CMake, a toolchain, a fronteira do núcleo e o primeiro executável local. Janela, GPU em execução, shaders, loop, input, câmera, cena, rede, servidor, inferência, editor e mundo ficam para suas fases.

## Arquitetura e C++

- Mantenha a arquitetura orientada ao jogo. Use interfaces apenas nas fronteiras que já têm uma necessidade concreta. Evite módulos vazios, abstrações de engine generalista e dependências especulativas.
- Preserve o núcleo C++ portátil. Use CMake por alvos e dependências explícitas. Concentre SDL e APIs de SO na fronteira de plataforma. Separe a propriedade dos recursos e o ciclo de vida. Use RAII onde houver recursos a liberar e mantenha o código legível.
- Preserve quatro responsabilidades distintas: regras e estado lógico, estrutura e geometria, aparência, e percepção/renderização. Aparência e IA visual jamais assumem autoridade sobre regras, identidade, transformações ou geometria relevante.
- Preserve a autonomia da atualização local. Rede, disco pesado, decodificação e inferência jamais devem bloquear o caminho crítico do frame. Preserve a representação estrutural local quando recursos visuais falharem. Essas regras orientam as fases que implementarem o loop e os recursos.
- Preserve margem para identidades estáveis, escala espacial e autoridade de gameplay. Adie topologia, estruturas espaciais e protocolos até haver demanda da fase correspondente.
- Mantenha fontes privadas, pesos, datasets, segredos e cache gerado fora da distribuição do cliente e do versionamento automático. Verifique licenças antes de incorporar dependências ou conteúdo.
- Stack inicial proposta para a F0: C++17, MSVC e Windows x64, CMake, SDL3/SDL GPU e GLM. Confirme versões e configuração nos arquivos da milestone. O caminho inicial usa Debug para validação funcional. Registre versões, fontes, hashes e licenças conforme aplicável.

## Trabalho e evidência

1. Inspecione a raiz, a revisão, o diff e as instruções locais. Preserve alterações do usuário.
2. Confirme objetivo, pré-condições, limites, critérios e testes da milestone. Confira se o problema já tem solução no código antes de adicionar outra.
3. Faça a menor alteração completa. Gere diagnóstico acionável quando necessário. Preserve contratos e comportamentos aceitos.
4. Execute os testes pertinentes no ambiente disponível. Para o G0, exija evidência de clone limpo no Windows x64 de referência. Separe build, link e execução no relatório. Registre o que ficou pendente e por quê.
5. Relate revisão ou diff, arquivos, decisões, comandos e resultados reais, evidência por critério, desvios, riscos e tempo conhecido. Atualize os documentos pertinentes sem sobrescrever o overview. Preserve informações suficientes para retomar em outro harness.
6. Aguarde a revisão antes de avançar. Preserve o trabalho local e faça push ou publicação somente com autorização explícita.

Use o catálogo em `.agents/skills/` conforme a tarefa. Se o harness não descobrir a skill, abra seu `SKILL.md` diretamente. Para troca de agente, use o estado do Git, os documentos e os resultados como contexto explícito. Responda em português do Brasil.
