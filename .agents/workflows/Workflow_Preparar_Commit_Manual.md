---
trigger: manual
description: Preparar documentação, versão do pacote e mensagem de commit para execução via script git_manager.bat
---

# Workflow: Preparar Commit e Documentação para Envio Manual via Script `.bat`

Este workflow orienta o agente quando o usuário solicita a preparação da nova versão ou commit para que o próprio usuário execute o envio através do script interativo `git_manager.bat` (ex: *"prepare a nova versão"*, *"prepare o commit"*, *"vou rodar o script de git"*).

> [!NOTE]
> **Fluxo de Trabalho Manual**: O agente NUNCA deve executar `git commit` nem `git push` neste workflow. O papel do agente é preparar a documentação no `CHANGELOG.md`, incrementar a versão e fornecer a mensagem de commit para o usuário colar no `git_manager.bat`.

---

## Passo a Passo Operacional do Agente:

### 1. Incrementar Versão (Se aplicável)
- **`package.json`**: Se o projeto possuir `package.json` no WebApp, incremente a versão (ex: `1.1.0` -> `1.2.0` para novas funcionalidades, ou `1.1.1` para correções).
- **Firmware C++**: Caso haja constante de versão no `.ino`/`.h`, atualize a versão correspondente.

### 2. Registrar o Histórico no `CHANGELOG.md` e Atualizar o `README.md`
- **Migração Inicial**: Caso o projeto possua versões antigas no `README.md`, mova para o `CHANGELOG.md`. No `README.md`, mantenha apenas a indicação da **ÚLTIMA VERSÃO ATUAL** e o link para o `CHANGELOG.md`.
- **Adicionar Nova Versão**: Insira a nova versão no **TOPO** do arquivo `CHANGELOG.md` (ordem cronológica inversa).

### 3. Gerar a Mensagem de Commit Recomendada
- Monte uma string de commit limpa e padronizada.
- Exemplo: `release: v1.0.0 - Implementado controle PID e dashboard web`

### 4. Apresentar Instruções Finais ao Usuário no Chat
- Notifique o usuário no chat fornecendo a mensagem pronta para cópia:
  ```text
  Tudo pronto! A versão e o CHANGELOG.md foram atualizados.

  - Versão Atual: X.Y.Z
  - README.md: Atualizado com a indicação da última versão e link para o histórico.
  - CHANGELOG.md: Atualizado com o registro detalhado no topo.

  Copie esta mensagem de commit:
  release: vX.Y.Z - <resumo das alterações>

  Agora basta abrir o git_manager.bat, escolher a Opção 1 e colar a mensagem!
  ```
