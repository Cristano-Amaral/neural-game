---
name: neural-game-debug
description: "Use para reproduzir crashes, falhas de inicialização, regressões ou erros de build e reunir diagnóstico verificável no Neural Game."
---

# Diagnóstico do Neural Game

1. Capture o esperado, o observado, os passos mínimos, a revisão, o ambiente e a última configuração conhecida que funcionou. Preserve logs primários.
2. Distinga configuração, compilação, link, carregamento e falha em execução. Comece pelo primeiro erro relevante. Para crashes, capture call stack, frames com símbolos, mensagem de erro e ação imediatamente anterior. No Visual Studio, consulte a janela Call Stack se houver uma sessão de depuração.
3. Formule uma hipótese que possa ser testada. Introduza somente o diagnóstico necessário e dentro da milestone. Confira erros na fronteira onde surgiram, sem expor segredos ou conteúdo privado.
4. Teste a menor correção que trate a causa. Repita a reprodução e a verificação do caminho de sucesso. Se faltar acesso, entregue os passos e a evidência que ainda precisa ser coletada.
5. Se a investigação precisar mudar de sessão ou harness, passe revisão, diff, hipótese, tentativas, logs e próximos passos no handoff. Preserve o histórico útil e as alterações do usuário.
