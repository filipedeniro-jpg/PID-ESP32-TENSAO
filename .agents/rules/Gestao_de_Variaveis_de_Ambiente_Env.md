---
trigger: always_on
---

# Regra: Gestão de Variáveis de Ambiente (`.env`) e Credenciais

Esta regra aplica-se a **TODOS OS PROJETOS** (Web, Backend, Mobile Android, IoT/ESP32, Scripts).

### 1. Concentração Obrigatória de Credenciais no `.env`
- **Centralização de Segredos**: Toda e qualquer chave de API (Firebase, OpenAI, Telegram), URL de webhook, token de acesso, credencial de banco de dados ou variável configurável DEVE estar obrigatoriamente isolada no arquivo `.env` na raiz do projeto.
- **Proibição de Chaves Hardcoded**: É PROIBIDO escrever chaves ou URLs fixas no meio dos arquivos de código (`.ts`, `.tsx`, `.js`, `.py`, `.kt`, `.cpp`, `.gs`). Todas as referências devem consumir o arquivo `.env` (ex: `import.meta.env.VITE_*`, `process.env.*` ou variáveis equivalentes).

### 2. Projetos Existentes vs Projetos Novos
- **Migração de Projetos Antigos**: Ao atuar em um projeto existente onde credenciais ou URLs estejam chumbadas diretamente nos arquivos de código, refatore-as imediatamente extraindo-as para o arquivo `.env` do projeto.
- **Projetos Novos**: Crie o arquivo `.env` desde a fundação da aplicação, organizando todas as chaves em seções comentadas.

### 3. Rastreamento e Backup do `.env` no Git
- **Backup no Repositório Pessoal**: Nos projetos do usuário, o arquivo `.env` DEVE ser mantido rastreado pelo Git e enviado no backup para o GitHub (autorizado no `.gitignore`).
- **Futura Versão de Distribuição**: Caso o projeto venha a ser transformado em um aplicativo público/distribuível no futuro, o arquivo `.env` será removido do rastreamento do Git antes da distribuição pública.
