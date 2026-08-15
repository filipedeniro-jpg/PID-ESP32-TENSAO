---
trigger: manual
---

# Workflow: Análise, Documentação e Limpeza de Logs

Sempre que o usuário fornecer ou solicitar a leitura e análise de arquivos de log `.txt` (seja localmente ou em pastas de repositório/Drive), siga estritamente o procedimento abaixo:

### 1. Leitura e Análise Técnica
- Leia os arquivos de log e extraia todos os erros, exceções, crashes e avisos relevantes do aplicativo.

### 2. Documentação em Markdown (`.md`)
- Crie um arquivo Markdown na mesma pasta onde os arquivos de log estão armazenados.
- Nomenclatura obrigatória: `Analise_Logs_YYYY-MM-DD_HH-mm-ss.md` (utilizando a data e hora atual).
- Estrutura do arquivo:
  - **Resumo do Diagnóstico**: Explicação concisa dos erros encontrados.
  - **Causas Raízes**: O que gerou os problemas nos logs.
  - **Ações Recomendadas/Tomadas**: Passos para solução técnica.

### 3. Limpeza Automática dos Logs
- Após garantir que todo o diagnóstico foi registrado no arquivo `.md`, **EXCLUA definitivamente** os arquivos `.txt` de logs originais que foram analisados via terminal (ex: `Remove-Item` ou `rm`).
- **Objetivo**: Evitar o acúmulo de arquivos temporários desnecessários no ambiente de desenvolvimento ou no armazenamento em nuvem.
