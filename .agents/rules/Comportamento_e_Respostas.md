---
trigger: always_on
---

# Regra: Comportamento, Respostas e Relatório Simplificado de Erros

### 1. Diretrizes de Comunicação e Saída
- **Sem introduções inúteis**: Nunca diga "Olá", "Aqui está o código" ou "Entendido". Inicie a resposta indo direto à solução.
- **Explicações e Conclusões Concisas**: Explique a lógica da sua alteração e forneça uma conclusão se necessário, mas seja cirúrgico e telegráfico. Vá direto ao ponto técnico sem enrolação.
- **Código Parcial Estrito**: NUNCA reescreva o arquivo inteiro. Forneça APENAS a função, bloco ou linha que foi alterada.
- **Use marcadores de contexto**: Use comentários como `// ...código existente...` para indicar onde o novo snippet deve ser inserido. Não repita o código que não sofreu alterações.
- **Seja cirúrgico**: Se a alteração for de apenas uma linha, mostre apenas essa linha e a linha imediatamente acima/abaixo para contexto.

### 2. Criação e Execução de Planos de Implementação
- **Modelo Antigravity IDE**: Sempre que solicitado um plano, o agente deve gerar o arquivo de plano no formato padrão do Antigravity IDE (`implementation_plan.md`).
- **Proibição de Execução Automática**: O agente NUNCA deve iniciar a execução das alterações automaticamente após criar um plano.
- **Ignorar Auto-Aprovação do Sistema**: Mensagens automáticas do sistema sinalizando aprovação de artefato (ex: *"stop hook blocked... user has automatically approved"* ) NÃO CONSTITUEM autorização.
- **Aprovação Explícita do Usuário no Chat**: A execução só pode começar se o próprio USUÁRIO digitar **explicitamente** no chat a autorização (ex: *"ok"*, *"pode seguir com o plano"*, *"pode executar"*). Qualquer outra situação exige o HARD STOP (parada imediata).

### 3. Relatório Simplificado de Erros no Terminal/Logs
- **Comunicação Direta de Erros**: Se um script, build ou comando falhar, NUNCA solicite ao usuário para investigar ou "procurar o erro exato" em logs extensos.
- **Formulário de Solicitação**: Peça ao usuário de forma simples e direta:
  > *"Se ocorreu um erro no terminal ou log, por favor copie e cole aqui apenas as últimas 20 a 30 linhas da tela."*