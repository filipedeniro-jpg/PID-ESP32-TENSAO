---
trigger: always_on
---

# Regra: Preservação de UI/Design e Diretrizes de UX/Notificações

### 1. Preservação de UI, Design e Funcionalidades
- **Preservar Componentes Existentes**: NUNCA delete botões, menus, sliders ou qualquer funcionalidade já existente no código, a não ser que a remoção seja solicitada explicitamente.
- **Preservar Estilo e Design**: Ao adicionar uma opção ou mover itens para submenus/modais, limite-se a encapsular ou reposicionar o código original. NUNCA reescreva a UI, altere esquemas de cores ou mude o estilo visual construído pelo usuário sem pedido direto.
- **Escopo de Interface Estrito**: Se a solicitação for *"adicione o botão X na tela Y"*, insira o botão e mantenha 100% do restante da tela intocado.
- **Verificação Prévia**: Antes de salvar modificações em arquivos de UI, certifique-se de que nenhum elemento antigo foi omitido ou removido acidentalmente.

### 2. Diretrizes de UI/UX, Toasts e Modais
- **Proibição Absoluta de Funções Nativas**: Jamais utilize `window.alert()`, `window.confirm()`, `window.prompt()` ou a API de `Notification` do navegador. Elas bloqueiam a execução da aplicação e degradam a experiência do usuário.
- **Sistema de Toasts**: Toda e qualquer comunicação de status, erro ou sucesso para o usuário deve ser feita através do Sistema de Toasts interno do app (suportando os estados `success`, `error`, `warning` e `info`).
- **Modais de Confirmação**: Para ações críticas que exigem resposta (Sim/Não), utilize modais de confirmação in-app.
- **Consistência Visual**: As interações devem herdar o CSS/Tema do Design System da aplicação e utilizar ícones da biblioteca Lucide quando aplicável.
