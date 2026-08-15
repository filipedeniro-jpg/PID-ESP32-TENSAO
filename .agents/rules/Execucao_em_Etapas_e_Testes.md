---
trigger: always_on
---

# Regra: Execução em Etapas e Checklist de Testes

### 1. Divisão Obrigatória por Etapas (Tarefas de Grande Escala)
- **Quebra em Módulos**: Quando o Plano de Solução exigir alterações no firmware e na interface Web, apresente o plano dividido em **Etapas Executáveis Isoladas** (ex: Etapa 1: Comunicação ESP32, Etapa 2: Interface Web PID).
- **Execução Faciada**: Execute **APENAS UMA ETAPA POR VEZ**, validando o código compilado e a lógica antes de prosseguir.

### 2. Documento Temporário de Teste Manual (`TESTE_TEMPORARIO.md`)
- **Criar Guia Passo a Passo de Teste**: Ao finalizar alterações no controle PID ou comunicação serial/Web, crie um arquivo temporário na raiz do projeto chamado `TESTE_TEMPORARIO.md`.
- **Conteúdo do Guia**:
  1. O que foi alterado.
  2. Passo a passo do teste no ESP32 / monitor serial e na dashboard web.
  3. Resultado esperado vs Sintomas de erro a observar.

### 3. Validação e Limpeza
- Após a confirmação do teste pelo usuário, delete o arquivo `TESTE_TEMPORARIO.md` para manter a raiz limpa.
