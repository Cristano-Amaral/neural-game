---
name: neural-game-performance
description: "Use para investigar gargalos medidos, desenhar benchmarks ou revisar uma otimização autorizada de renderização, memória, loading ou CPU no Neural Game."
---

# Performance do Neural Game

1. Confirme a permissão e o escopo da fase. Se ainda não existir caminho mensurável ou houver somente uma solicitação de fundação, registre o que poderá ser medido quando o recurso existir. O Debug da F0 é um teste funcional.
2. Defina uma baseline e controle revisão, configuração otimizada disponível, hardware, driver, resolução, cena, trajetória, entradas e estado de cache. Registre unidades, número de amostras e métricas disponíveis, por exemplo tempo de frame, variação, CPU/GPU, bytes ou tempo de carregamento.
3. Use o profiler ou os contadores disponíveis para localizar o gargalo. Trate FPS e frame time como medidas distintas de latência de rede ou input-to-photon.
4. Avalie uma hipótese por vez. Para excesso de draw calls, considere instancing. Para trabalho com objetos invisíveis, avalie culling e só considere estrutura espacial se o custo justificar. Para pressão de textura, avalie dimensões, mipmaps, compressão compatível com a GPU e seu impacto visual. Para mudanças futuras em sombras, LOD, billboards, vegetação, carregamento e cooking incremental, confirme o gargalo específico e a fase autorizada.
5. Compare antes e depois no mesmo cenário. Verifique artefatos, qualidade, estabilidade, memória e efeito sobre o caminho local. Evite copiar distâncias, resoluções, limites de VRAM ou números de cascatas do curso. Registre resultado, limitações e como reproduzir. Preserve startup, fallback e contratos vigentes.
