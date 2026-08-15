---
trigger: always_on
---

# Regra: Versionamento, Git e Workflow de Backup

### 1. Padrão Oficial de Incremento e Numeração de Versão (`MAJOR.MINOR.PATCH`)
- **Incremento Obrigatório a Cada Alteração**: Toda e qualquer alteração realizada no código (seja uma nova feature, uma refatoração ou a correção de uma única linha) DEVE vir acompanhada do incremento imediato na numeração da versão nos manifestos do projeto (`package.json`, `build.gradle.kts`, etc.) e no `CHANGELOG.md`.
- **Formato Semântico (`vMAJOR.MINOR.PATCH`)**:
  - **`MAJOR` (Primeiro número - ex: `v1.0.0` ➔ `v2.0.0`)**: Grandes reformulações, breaking mudanças de arquitetura ou redesenho completo do app.
  - **`MINOR` (Segundo número - ex: `v1.2.0` ➔ `v1.3.0`)**: Adição de novas telas, botões, rotas, ferramentas ou funcionalidades completas que funcionam sem quebrar o código anterior.
  - **`PATCH` (Terceiro número - ex: `v1.3.1` ➔ `v1.3.2`)**: Toda e qualquer pequena alteração, ajuste de layout, alinhamento, correção de bug ou otimização de linha.
- **Regra Android Extra (`versionCode`)**: Em aplicativos Android/Wear OS, sempre que o `versionName` for incrementado, o `versionCode` (inteiro) DEVE ser incrementado em +1 obrigatoriamente.

### 2. Padrão Oficial de Documentação de Histórico (`CHANGELOG.md`)
- **Histórico Exclusivo no `CHANGELOG.md`**: O histórico detalhado de edições e versões **NÃO DEVE** ser colocado no `README.md`. Ele pertence exclusivamente ao arquivo `CHANGELOG.md` na raiz do projeto.
- **Preservação Obrigatória do Histórico Acumulado**: NUNCA apague, substitua ou sobrescreva as notas de versões anteriores. O texto de todas as versões passadas DEVE ser mantido intacto. Toda nova versão deve ser inserida acumulativamente no topo do arquivo.
- **Estrutura Enxuta do `README.md`**: O `README.md` DEVE conter apenas a apresentação resumida do aplicativo e a menção explícita à **ÚLTIMA VERSÃO ATUAL (mais recente)**, acompanhada de um link markdown clicável direcionando o usuário para consultar o histórico completo no `CHANGELOG.md` (ex: `Consulte o histórico completo de edições no [CHANGELOG.md](CHANGELOG.md)`).
- **Migração de Projetos Antigos**: Em projetos existentes que tenham a seção de histórico de versões no `README.md`, migre essas notas para um novo arquivo `CHANGELOG.md` na raiz e substitua a seção no `README.md` por um link direto para o `CHANGELOG.md`.
- **Projetos Novos**: Crie o `CHANGELOG.md` desde a versão inicial (`v1.0.0`) e mantenha o `README.md` enxuto apenas com a apresentação do projeto e o link para o `CHANGELOG.md`.
- **Formato Cronológico Inverso**: No `CHANGELOG.md`, a versão mais recente deve sempre ficar no **TOPO** da lista.
- **Formato Obrigatório de Data e Hora (`DD/MM/AAAA HH:mm`)**: Toda entrada de nova versão no `CHANGELOG.md` DEVE utilizar obrigatoriamente a data no padrão brasileiro com horário: **`DD/MM/AAAA HH:mm`** (ex: `## [19.0.0] - 12/08/2026 11:27`). É PROIBIDO utilizar o formato americano `YYYY-MM-DD` ou omitir o horário no cabeçalho das novas versões do `CHANGELOG.md`.

### 3. Padrão Obrigatório do Gerenciador de Git Local (`git_manager.bat`)
Todo projeto **DEVE conter obrigatoriamente na sua raiz** o script interativo `git_manager.bat` para gerenciamento manual de backups, branches, commits e sincronizações no GitHub. O script DEVE conter o código-fonte modelo exato abaixo:

```cmd
@echo off
setlocal enabledelayedexpansion
set "ROOT_DIR=%~dp0"
set REPO_URL=https://github.com/usuario/meu-repositorio.git

:menu
cls
echo =======================================================
echo            GERENCIADOR GITHUB - REPOSITORIO
echo =======================================================
echo 1. Fazer Backup / Commit na branch principal (main)
echo 2. Enviar Backup para uma Branch Especifica (Nova ou Existente)
echo 3. Listar e Alternar entre Branches Existentes
echo 4. Sincronizar e Baixar Alteracoes (git pull)
echo 5. Ver Status das Alteracoes Locais (git status)
echo 6. Ver Historico de Commits (git log)
echo 7. Configurar / Alterar Link do Repositorio GitHub
echo 8. Desfazer Alteracoes Locais Nao Salvas
echo 9. Sair
echo =======================================================
set /p OPT="Escolha uma opcao: "

if "%OPT%"=="1" goto backup_main
if "%OPT%"=="2" goto backup_branch
if "%OPT%"=="3" goto switch_branch
if "%OPT%"=="4" goto pull
if "%OPT%"=="5" goto status
if "%OPT%"=="6" goto log
if "%OPT%"=="7" goto config_remote
if "%OPT%"=="8" goto discard
if "%OPT%"=="9" goto eof
goto menu

:backup_main
echo.
echo =======================================================
echo     EXECUTANDO BACKUP PARA A BRANCH PRINCIPAL (MAIN)
echo =======================================================
cd /d "%ROOT_DIR%"
if not exist .git (
    echo Inicializando repositorio Git local...
    git init
    git branch -M main
)

echo Garante que estamos na branch main...
git checkout main >nul 2>&1

echo Verificando conexao com o repositorio remoto...
git remote remove origin >nul 2>&1
git remote add origin %REPO_URL%

echo.
set /p MSG="Digite a mensagem do commit (ex: release: v1.0): "
if "!MSG!"=="" set MSG=Atualizacao do projeto (main)

echo.
echo Adicionando arquivos...
git add .
git add -f .agents/

echo.
echo Criando commit...
git commit -m "!MSG!"

echo.
echo Enviando para a branch main no GitHub...
git push -u origin main

if %ERRORLEVEL% neq 0 (
    echo.
    echo [AVISO] Tentando enviar com push forçado para inicializar o repositório...
    git push -u origin main --force
)

echo.
echo =======================================================
echo [SUCESSO] Backup enviado com sucesso para a branch main!
echo =======================================================
pause
goto menu

:backup_branch
echo.
echo =======================================================
echo   ENVIAR BACKUP PARA UMA BRANCH ESPECIFICA (NOVA/EXISTENTE)
echo =======================================================
cd /d "%ROOT_DIR%"
if not exist .git (
    echo Inicializando repositorio Git local...
    git init
)

echo Verificando conexao com o repositorio remoto...
git remote remove origin >nul 2>&1
git remote add origin %REPO_URL%

echo Sincronizando branches do GitHub (git fetch)...
git fetch --all >nul 2>&1

echo.
echo --- BRANCHES DISPONIVEIS LOCALMENTE E NO REMOTO ---
git branch -a
echo ---------------------------------------------------
echo.
set /p BNAME="Digite o nome da branch (existente ou nome da nova branch): "
if "!BNAME!"=="" (
    echo [ERRO] O nome da branch nao pode ser vazio!
    pause
    goto menu
)

echo Alternando/Criando a branch "!BNAME!"...
git checkout !BNAME! >nul 2>&1
if %ERRORLEVEL% neq 0 (
    git checkout -b !BNAME! origin/!BNAME! >nul 2>&1
    if %ERRORLEVEL% neq 0 (
        echo Branch remota nao encontrada. Criando nova branch "!BNAME!"...
        git checkout -b !BNAME!
    )
)

echo.
set /p MSG="Digite a mensagem do commit para a branch !BNAME!: "
if "!MSG!"=="" set MSG=Atualizacao na branch !BNAME!

echo.
echo Adicionando arquivos...
git add .
git add -f .agents/

echo.
echo Criando commit...
git commit -m "!MSG!"

echo.
echo Enviando atualizacoes da branch "!BNAME!" para o GitHub...
git push -u origin !BNAME!

echo.
echo =======================================================
echo [SUCESSO] Branch "!BNAME!" atualizada e enviada ao GitHub!
echo =======================================================
pause
goto menu

:switch_branch
echo.
echo =======================================================
echo           BRANCHES DISPONIVEIS NO REPOSITORIO
echo =======================================================
cd /d "%ROOT_DIR%"
git remote remove origin >nul 2>&1
git remote add origin %REPO_URL%
git fetch --all >nul 2>&1

echo.
git branch -a
echo.
set /p TARGET_B="Digite o nome da branch para a qual deseja alternar: "
if not "!TARGET_B!"=="" (
    git checkout !TARGET_B! >nul 2>&1
    if %ERRORLEVEL% neq 0 (
        git checkout -b !TARGET_B! origin/!TARGET_B!
    )
)
pause
goto menu

:pull
echo.
echo Baixando ultimas alteracoes do GitHub...
cd /d "%ROOT_DIR%"
set /p PULL_B="Digite o nome da branch para fazer pull (Enter para main): "
if "!PULL_B!"=="" set PULL_B=main
git pull origin !PULL_B!
pause
goto menu

:status
echo.
echo Status atual das alteracoes no seu computador:
cd /d "%ROOT_DIR%"
git status
pause
goto menu

:log
echo.
echo Historico dos ultimos 10 commits da branch atual:
cd /d "%ROOT_DIR%"
git log --oneline -n 10
pause
goto menu

:config_remote
echo.
echo URL atual do repositório: %REPO_URL%
echo.
set /p NEW_URL="Digite a nova URL do repositorio (ex: https://github.com/usuario/repo.git): "
if not "!NEW_URL!"=="" (
    set REPO_URL=!NEW_URL!
    cd /d "%ROOT_DIR%"
    git remote remove origin >nul 2>&1
    git remote add origin !NEW_URL!
    echo Repositorio atualizado para: !NEW_URL!
)
pause
goto menu

:discard
echo.
echo [ATENCAO] Esta opcao descarta TODAS as alteracoes locais nao salvas!
set /p CONFIRM="Tem certeza que deseja descartar? (S/N): "
if /i "!CONFIRM!"=="S" (
    cd /d "%ROOT_DIR%"
    git checkout .
    git clean -fd
    echo Alteracoes locais descartadas com sucesso.
) else (
    echo Operacao cancelada.
)
pause
goto menu
```

### 4. Proibição de Comandos Destrutivos e Restauração Sem Aprovação
- **Proibição Absoluta**: É **EXTREMAMENTE PROIBIDO** utilizar comandos como `git checkout`, `git reset`, `git restore` ou qualquer comando que reverta ou sobrescreva arquivos locais com base no repositório remoto (ou HEAD) sem a **expressa aprovação do usuário**.
- **Preservação de Alterações Locais**: O usuário frequentemente possui alterações locais valiosas que ainda não foram comitadas. Reverter o repositório destrói esse trabalho não salvo de forma irreversible. O estado local do usuário é soberano.

### 5. Uso Estratégico de Branches (Ramos) para Testes e Estabilidade
- **Branch `main` (Produção / Versão Estável)**: Reservada exclusivamente para código validado, funcionando e pronto para produção.
- **Branches de Desenvolvimento e Testes (ex: `dev`, `teste`, `feature/*`)**: Recomendadas para desenvolver novas funcionalidades, realizar testes e experimentos sem afetar a estabilidade da branch `main`.
- **Isolamento de Versões de Teste**: Alterações, commits e pushes realizados em branches de teste permanecem isolados e não afetam o histórico oficial da `main` até que o usuário decida fazer a junção (`merge`).

### 6. Proibição de Automação de Git (Commits e Push)
- **Comando Explícito**: É **ESTRITAMENTE PROIBIDO** executar `git add`, `git commit` ou `git push` automaticamente após alterações de código. O fluxo de desenvolvimento deve ser separado do fluxo de backup. O Git é de controle exclusivo do usuário.

### 7. Execução de Backup (Quando Solicitado Explicitamente)
Quando o usuário solicitar explicitamente (ex: "faça o backup" ou "envie para o GitHub"):
1. **Exclusões Obrigatórias**: NUNCA inclua pastas de build ou dependências (ex: `node_modules`, `.gradle`, `build/`, `.idea/`, `local.properties`). Mantenha a pasta `.agent/` e os arquivos de regras no backup.
2. **Changelog no `CHANGELOG.md`**: Atualize o histórico de versões no topo do arquivo `CHANGELOG.md` com linguagem didática, acessível e direta.
3. **Finalização com Push**: O fluxo de backup só é considerado completo após a execução bem-sucedida do `git push`.