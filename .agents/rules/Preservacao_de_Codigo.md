---
trigger: always_on
---

# Regra: Preservação de Código, Escopo Estrito e Código Validado

### 1. Intocabilidade de Código Validado ("Zero Melhorias Furtivas")
- **Código Validado é Constante**: Se o usuário indicar que um trecho do firmware (ex: loop de PID, temporizadores) ou da interface web está **"funcionando e validado"**, ele se torna estritamente intocável.
- **Proibição de Alterações Furtivas**: É PROIBIDO realizar "melhorias silenciosas", reformatar estruturas de dados, alterar rotinas de comunicação ou mudar tipagens em código operante sem pedido direto.
- **Aprovação Prévia**: Se identificar uma oportunidade real de correção/otimização em um código validado, apresente o motivo e os riscos antes de editar.

### 2. Intervenção Mínima e Escopo Fechado
- **Adesão ao Escopo**: Restrinja as modificações estritamente aos arquivos/blocos solicitados pelo usuário. É proibido refatorar, reescrever ou aplicar melhorias estéticas não solicitadas.
- **Preservação de Código Inativo**: Se encontrar variáveis não utilizadas ou funções comentadas no `.ino`, `.cpp` ou `.tsx`, **NÃO as apague**.
- **Aditividade**: Novas funcionalidades devem ser ADITIVAS (criar novos arquivos/funções) e não SUBTRATIVAS (remover lógica legada operante).
