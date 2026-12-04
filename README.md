# Neural Game — pacote de preparação dos agentes

## Executar o cliente — F1 / M1.4

Na raiz do repositório, em PowerShell no Windows x64:

```powershell
cmake --preset windows-x64
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --output-on-failure --no-tests=error
& .\build\windows-x64\client\Debug\game_client.exe
& .\build\windows-x64\client\Debug\game_client.exe --smoke
```

A execução padrão abre `Neural Game - M1.4`, apresenta chão, cubo e cilindro em perspectiva sobre fundo azul-petróleo
e informa o driver SDL GPU no terminal. Feche pelo controle da janela.
`--smoke` conserva a mensagem da F0 e retorna 0 sem vídeo.

O build gráfico usa o DXC do Windows SDK. Consulte [build e execução](docs/BUILD_AND_RUN.md#f1--m13--cena-estática).

## Registro histórico do build — F0

Console C++17. A M0.2 integra SDL3/GLM em verificações separadas e requer
rede no primeiro configure. Na M0.3, o cliente compõe um núcleo C++17
portátil e uma plataforma que inicializa/encerra SDL sem vídeo.
Requer Windows x64, Visual Studio
2022 ou Build Tools 2022 com Desktop C++, Windows SDK e CMake >= 3.28.
Depois de publicar a branch, para um clone novo em PowerShell (destino inexistente):

```powershell
git clone --single-branch --branch f0/m0.4-build-primeiro-executavel https://github.com/Cristano-Amaral/neural-game.git neural-game-validacao
Set-Location neural-game-validacao
git rev-parse HEAD
git status --short --branch
```

Na raiz do clone:

```powershell
cmake --list-presets=all
cmake --preset windows-x64
cmake --build --preset windows-debug --parallel 4
ctest --preset windows-debug --no-tests=error -V
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
& .\build\windows-x64\client\Debug\game_client.exe
$LASTEXITCODE
```

Saída esperada: `Neural Game: inicializacao M0.1.` e retorno `0`.
CTest deve descobrir três testes: SDL GPU, GLM e game_client_smoke.
O smoke executa o binário real, exige a saída exata e retorno 0, com limite
de 5 s para o processo e timeout externo de 10 s no CTest.
Executável: `<raiz-do-clone>\build\windows-x64\client\Debug\game_client.exe`.
M0.4 está em validação; o G0 exige repetir em clone limpo do commit publicado
que contém as mudanças, antes do merge. O procedimento completo e a distinção
da candidata em diff local estão em docs/BUILD_AND_RUN.md.
Para compilar somente o núcleo, sem obter SDL/GLM:

```powershell
cmake --preset windows-x64 -B build/core-only -DNEURAL_GAME_BUILD_CLIENT=OFF
cmake --build build/core-only --config Debug --target game_core
```

Veja [ambiente e reprodução](docs/BUILD_AND_RUN.md),
[evidências](docs/TESTS.md) e [índice de milestones](docs/INDEX_MILESTONES.md).

Extraia o ZIP e abra a pasta `neural-game` como raiz do projeto em cada ferramenta. Se já houver uma raiz para o projeto, copie seu conteúdo, inclusive as pastas com ponto, revisando arquivos existentes antes de substituir. O pacote contém instruções, skills e contexto para a preparação. O primeiro build será criado pela milestone M0.1 e validado conforme o plano da F0.

| Ferramenta | Instruções do workspace | Skills |
|---|---|---|
| Codex | `AGENTS.md` | `.agents/skills/` |
| Cursor | `AGENTS.md` | `.agents/skills/` em versões com suporte ao caminho compartilhado. Alternativa para versões que só encontrem o caminho próprio: copiar as pastas das skills para `.cursor/skills/`. |
| Google Antigravity | `AGENTS.md` | `.agents/skills/` |
| Qwen Code | `AGENTS.md` com `QWEN.md` como entrada de compatibilidade | `.agents/skills/` em versões com suporte ao caminho compartilhado. Alternativa para versões que só encontrem o caminho próprio: copiar as pastas para `.qwen/skills/`. |
| Claude Code | `CLAUDE.md` importa `AGENTS.md` | `.claude/skills/` |

Use versões com suporte a Agent Skills. Abra uma sessão nova na raiz após extrair. As cópias do Claude são arquivos comuns para funcionar também no Windows. Edite primeiro em `.agents/skills/` e replique a pasta alterada em `.claude/skills/`. A configuração é local ao projeto. Para IDEs, use o modo Agent e confirme que o diretório aberto é a raiz. Para CLIs, inicie o processo nessa pasta.

## Verificação inicial em cada ferramenta

Peça ao agente: “Leia as instruções do Neural Game e faça um inventário, sem alterar arquivos. Diga qual é o estado da F0, quais são os limites da fase e quais skills aparecem na sessão.” Quando disponível, abra o catálogo de skills da ferramenta e localize os quatro nomes abaixo. A ferramenta pode descobrir a skill por nome ou precisar que você mencione o arquivo. Se a descoberta automática falhar, peça que leia diretamente `.agents/skills/<nome>/SKILL.md`. No Claude Code, `/memory` ajuda a verificar a origem das instruções.

| Skill | Uso |
|---|---|
| `neural-game-milestone` | Executar ou revisar uma milestone autorizada. |
| `neural-game-build` | Configurar, testar ou diagnosticar o build e a fronteira do núcleo. |
| `neural-game-debug` | Reproduzir falhas e produzir evidências de diagnóstico. |
| `neural-game-performance` | Medir e avaliar uma otimização autorizada, a partir de um gargalo real. |

Veja [estado inicial](docs/STATUS.md), [overview](docs/OVERVIEW.md) e [aplicação das referências da masterclass](docs/REFERENCIAS_DE_DESENVOLVIMENTO.md).

Documentação das ferramentas

- [Codex — Skills](https://developers.openai.com/codex/skills/)
- [Cursor — lançamento do suporte a skills](https://cursor.com/changelog/2-4) e [caminhos de descoberta](https://proskills.dev/cursor-skills)
- [Antigravity — regras](https://antigravity.google/docs/learn/prompting) e [skills](https://antigravity.google/docs/skills/)
- [Qwen Code — contexto](https://qwenlm.github.io/qwen-code-docs/en/users/features/memory/) e [skills](https://qwenlm.github.io/qwen-code-docs/en/users/features/skills/)
- [Claude Code — contexto](https://code.claude.com/docs/en/memory) e [skills](https://code.claude.com/docs/en/skills)
