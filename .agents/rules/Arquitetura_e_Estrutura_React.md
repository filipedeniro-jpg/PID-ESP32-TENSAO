---
trigger: always_on
---

# Regra: Arquitetura e Estrutura de Código Web / React

### 1. Proibição Absoluta de `App.tsx` Monolítico ("God File")
- **`App.tsx` Enxuto (Máximo ~50 linhas)**: O arquivo `App.tsx` JAMAIS deve conter lógicas de telas, formulários, modais, estados locais complexos ou centenas de linhas de código.
- **Função Única do `App.tsx`**: O `App.tsx` serve unicamente para encadear Provedores Globais (`Context.Provider`, `QueryClientProvider`, etc.) e o Roteador Principal (`Routes`/`BrowserRouter`). Todo o restante do código DEVE estar isolado dentro de páginas (`/pages`) e componentes (`/components`).

### 2. Separação entre UI e Lógica (Custom Hooks)
- **Para novos componentes**: NUNCA crie um arquivo `.tsx` misturando UI com lógica complexa, cálculos ou mais de dois `useState`/`useEffect`. Crie automaticamente o arquivo de UI e um arquivo de Hook correspondente (ex: `PIDDashboard.tsx` e `usePIDDashboard.ts`).
- **Para componentes existentes**: Se for solicitado editar um arquivo `.tsx` que já está misturado e grande, pare e pergunte explicitamente: *"Este arquivo está muito grande. Quer que eu separe a lógica em um Custom Hook antes de aplicarmos a alteração?"*.

### 3. Estrutura de Diretórios, Serviços e Organização
- **Isolamento de Serviços (API/Integrações/Sockets)**: Nunca coloque chamadas diretas de WebSockets, HTTP ou comunicação serial/ESP32 dentro dos componentes React. Extraia essas comunicações para a pasta `/src/services/` (ex: `esp32.service.ts`, `websocket.service.ts`).
- **Funções Auxiliares (`/src/utils/`)**: Qualquer função de cálculo PID, conversão de unidades ou formatação deve ser movida para a pasta `/src/utils/` e importada quando necessário.
- **Centralização de Contextos**: Todo Contexto React deve ir para a pasta `/src/contexts/`.
- **Centralização de Tipos**: Toda interface e tipo do TypeScript deve ir para a pasta `/src/types/`. Não crie arquivos `.d.ts` ou `.ts` de tipagem misturados nas pastas de componentes.
