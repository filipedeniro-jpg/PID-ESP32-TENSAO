---
trigger: manual
---

# Workflow: Backup GitHub

Esta é a regra e o procedimento operacional padrão que o agente deve seguir **EXCLUSIVAMENTE** quando o usuário solicitar a realização de um backup no GitHub (ex: "faça o backup", "mande para o GitHub", "atualize o repositório").

> [!WARNING]
> **Gatilho Estritamente Manual**: O agente NUNCA deve realizar esse workflow de forma automática ou preditiva. A ordem deve partir sempre e explicitamente do usuário.

---

## 1. Diretrizes do Backup

### A. O Que Enviar no Upload
- Envie **TODOS** os arquivos e pastas da raiz do projeto.
- **Exceções Obrigatórias (Ignorar)**: Pastas e arquivos de build, pacotes ou caches (ex: `node_modules/`, `build/`, `.idea/`, `dist/`).
- **Arquivos de Agente e Regras**: Pastas de configuração do agente (ex: `.agents/`) e arquivos de regras em `.md` **DEVEM** ser incluídos no commit.

### B. Changelog e Histórico de Versões (`README.md`)
Sempre que acionado o backup, atualize obrigatoriamente o arquivo `README.md` da raiz do projeto seguindo estas normas:
1. **Incremento de Versão**: Atualize a versão sequencialmente (ex: `1.0.0` para o primeiro backup, `1.1.0` para o seguinte).
2. **Ordem Cronológica Inversa**: A versão mais recente DEVE sempre ficar no **TOPO** da lista do histórico de alterações.
3. **Detalhamento das Mudanças**: Descreva de forma clara o que foi adicionado, modificado, corrigido ou removido (firmware ESP32 e dashboard Web).
4. **Linguagem Acessível**: Escreva a documentação em linguagem simples e didática em pt-BR.

---

## 2. Instrução Operacional de Execução

Ao receber a solicitação de backup, execute a sequência exata no terminal integrado:

1. **Atualizar Documentação**: Edite o `README.md` com o changelog da nova versão.
2. **Verificar Git Local**: Inicialize/Garanta a integridade do Git local (`git init` se necessário).
3. **Adicionar Arquivos**: Execute `git add .` (respeitando as exceções de build).
4. **Criar Commit**: Execute `git commit -m "release: versão X.X.X - <resumo simples das alterações>"`.
5. **Enviar para a Nuvem**: Execute `git push -u origin main` (ou `master` dependendo da branch).
