---
trigger: always_on
---

# Regra: Modularidade Extrema, Arquivos Pequenos e Economia de Tokens

### 1. Diretriz Principal: Proibição de Arquivos Grandes e Monolíticos ("God Files")
- **Validade Universal para QUALQUER Arquivo**: Esta regra aplica-se rigorosamente a **QUALQUER** tipo de arquivo (`App.tsx`, `main.cpp`, `ControlePID.cpp`, `styles.css`, etc.). Um arquivo `App.tsx` ou `main.cpp` com centenas ou milhares de linhas é um **erro grave de arquitetura**.
- **Economia de Tokens**: Arquivos extensos consomem milhares de tokens desnecessariamente a cada leitura/edição.
- **Responsabilidade Única (SRP)**: Cada arquivo deve ter um propósito único, curto e cirúrgico. Divida funções PID, leituras de sensores, conexões de rede e componentes web em arquivos independentes.

### 2. Aplicação em Arquivos Principais
- Arquivos como `App.tsx` ou `main.cpp` devem apenas inicializar/rotear a aplicação. Isole lógicas de controle, atuadores e componentes visuais em subarquivos pequenos.
