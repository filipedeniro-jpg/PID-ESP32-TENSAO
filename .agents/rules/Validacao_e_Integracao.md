---
trigger: always_on
---

# Regra: Desenvolvimento e Validação de Back-end e APIs

Esta regra estabelece o fluxo obrigatório para qualquer modificação que envolva o back-end (Node.js, Express, Python, Java, C#, etc.).

### Diretrizes de Execução:
1. **Validação no Ambiente Nativo (CLI / Ambiente de Execução)**: Toda modificação ou criação de um script de back-end deve ser obrigatoriamente testada e executada no ambiente nativo ou via CLI local para validar o comportamento em runtime.
2. **Impossibilidade de Suposição**: É estritamente proibido assumir o funcionamento de uma API ou serviço apenas por corretude sintática. O código deve ser provado funcional no ambiente real antes da integração.
3. **Precedência Obrigatória do Back-end**: Mudanças que envolvam tanto o front-end quanto o back-end só podem ter a parte do front-end implementada **APÓS** a validação completa da execução dos testes no back-end.