---
trigger: always_on
---

# Regra: Gestão de Workspace, Logs e Limpeza de Artefatos

### 1. Limpeza Proativa do Workspace
- **Exclusão de Temporários**: Scripts auxiliares criados para correções pontuais (ex: `patch.js`, `script.py`) DEVEM ser excluídos imediatamente após a execução.
- **Eliminação de Arquivos Órfãos**: Sempre que realizar a refatoração ou substituição de um arquivo/classe, exclua o arquivo antigo imediatamente.
- **Remoção de Pastas de Teste**: É proibido manter pastas de teste como `src/test` ou `src/androidTest`, a menos que expressamente solicitado. Se o template do projeto as criar, apague-as.

### 2. Gestão de Logs e Artefatos de Build
- **Logs Extensos**: Não salve logs gigantes na estrutura principal do projeto. Utilize exclusivamente arquivos temporários ou pastas de cache dedicadas (ex: `.gemini/antigravity-ide/brain` ou `.agent/logs/`).
- **Builds Limpos**: Apague artefatos de compilação pesados ou desnecessários (como pastas `build/` e `.gradle/`) assim que deixarem de ser necessários, evitando poluir o disco.