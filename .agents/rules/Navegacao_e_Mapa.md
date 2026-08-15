# Regra: Navegação, Análise e Padrão Obrigatório do Mapa do Projeto

### 1. Diretriz de Leitura e Foco Cirúrgico
- **Leitura Obrigatória do Mapa**: Antes de abrir ou analisar qualquer código-fonte, a IA **DEVE LER OBRIGATORIAMENTE** o arquivo `MAPA_DO_PROJETO.md` na raiz do repositório.
- **Diferenciação de Módulos Homônimos/Semelhantes**: Caso existam ferramentas ou componentes com nomes parecidos no mapa (ex: gerador de propostas solar vs gerador de propostas comerciais de projetos gerais), a IA **DEVE consultar explicitamente a descrição e as tags de diferenciação no mapa** antes de abrir qualquer arquivo.
- **Leitura Direta por Linha (`#L<inicio>-L<fim>`)**: Quando o `MAPA_DO_PROJETO.md` indicar o intervalo de linhas de uma função ou manipulador (ex: `ProposalView.tsx: handlePrint() #L45-L120`), a IA deve utilizar a ferramenta de visualização especificando exatamente aquele intervalo de linhas (`StartLine` e `EndLine`), sem ler o arquivo inteiro de 800 linhas.
- **Rastreamento Cirúrgico em Cadeia (State ➔ UI ➔ Export)**: Ao rastrear alterações de dados em um fluxo (ex: novo campo no formulário), siga estritamente a ordem mapeada sem abrir arquivos alheios ao fluxo:
  1. Tipagem (`types.ts#L...`)
  2. Estado Inicial (`constants.ts#L...`)
  3. Lógica/Hook (`use...ts#L...`)
  4. Formulário UI (`...Form.tsx#L...`)
  5. Exportação/Impressão (`...PDF.tsx` ou `...View.tsx#L...`)

---

### 2. Padrão Obrigatório de Estrutura do `MAPA_DO_PROJETO.md`
Todo projeto **DEVE** ter seu `MAPA_DO_PROJETO.md` categorizado por seções com links markdown clicáveis contendo os nomes das funções principais, intervalos de linha (`#L`) e descrições curtas de diferenciação (`[Arquivo: funcao()](file:///caminho/do/arquivo#L10-L45) - Descrição`):

```markdown
# Mapa do Projeto - Arquitetura e Estrutura

## 📚 Stack e Dependências Principais (`package.json` ou manifesto)
- **Frontend / UI**: Tecnologias e bibliotecas principais (ex: React 18, TypeScript, Tailwind CSS, Lucide React).
- **Backend / APIs**: APIs, Banco de dados, serviços externos ou automações (ex: Node.js, GAS, Firebase, SQLite).

---

## 🌐 Services & Backend Scripts (Com Mapeamento por Linhas `#L`)

### Google Apps Script Backend (`/gas`) ou APIs Node
- [Auth.gs: validarUsuario()](file:///caminho/gas/Auth.gs#L12-L85) - Validação de login e token
- [Main.gs: doPost()](file:///caminho/gas/Main.gs#L15-L60) - Roteador principal de POST

---

## 🎨 Componentes (UI)

### Componentes Raiz (`/components` ou telas principais)
- [MeuComponente.tsx](file:///caminho/components/MeuComponente.tsx#L1-L80)

### Módulos / Ferramentas Específicas (`/components/tools`)
> **Diferenciação de Módulos**: Mantenha clareza nas descrições de ferramentas com nomes semelhantes.
- [ProposalGenerator.tsx](file:///caminho/components/tools/ProposalGenerator.tsx#L1-L120) - **[SOLAR]** Container do Gerador de Propostas Solar
- [ProjectProposal.tsx](file:///caminho/components/tools/ProjectProposal.tsx#L1-L110) - **[GERAL]** Container de Propostas de Projetos Gerais

---

## ⚡ Hooks & Lógica de Negócio (`/hooks` ou controllers)
- [useProposalGenerator.ts](file:///caminho/hooks/useProposalGenerator.ts#L10-L55) - **[SOLAR]** Estado e lógicas do Gerador Solar

---

## 🛠️ Utils, Contextos & Tipagem (`/utils`, `/contexts`, `/types`)
- [calculator.ts: calcularConsumo()](file:///caminho/utils/calculator.ts#L5-L40) - Motor de cálculo solar
- [ToastContext.tsx](file:///caminho/contexts/ToastContext.tsx#L1-L60) - Notificações flutuantes
- [types.ts](file:///caminho/types/types.ts#L1-L50) - Tipagens de estado global

---

## 📦 Outros (Configurações, Documentação e Entradas)
- [App.tsx](file:///caminho/App.tsx#L1-L50)
- [package.json](file:///caminho/package.json)
```

---

### 3. Manutenção Contínua e Atualização das Linhas
- **Sincronização Obrigatória de Funções, Descrições e Linhas**: Sempre que a IA alterar, criar ou refatorar uma função ou componente, ela **DEVE** atualizar o `MAPA_DO_PROJETO.md` registrando a função principal, o intervalo de linhas atualizado (`#L<inicio>-L<fim>`) e uma breve tag de diferenciação caso haja arquivos homônimos.

---

### 4. Enriquecimento Proativo e Mapeamento Granular de Arquivos Extensos
- **Desmembramento Obrigatório em Sub-bullets por Função/Seção**: NUNCA limite o mapeamento de um arquivo extenso a uma única linha genérica (ex: `[PdfMerger.tsx](...#L1-L450)`). Sempre que a IA analisar, refatorar ou modificar um arquivo extenso ou com múltiplas responsabilidades, ela **DEVE desmembrar o mapa em sub-bullets granulares**, vinculando cada função, manipulador, serviço ou bloco de UI ao seu link com intervalo de linhas exato (`#L<inicio>-L<fim>`).
- **Exemplo Obrigatório de Detalhamento Granular**:
  ```markdown
  - [PdfMerger.tsx](file:///caminho/components/tools/PdfMerger.tsx#L1-L425) - **[DOCS]** Container do Juntador de Documentos
    - [Header & Status Sync](file:///caminho/components/tools/PdfMerger.tsx#L45-L105) - Barra superior, status e botão "Baixar PDF"
    - [Toolbar da Biblioteca](file:///caminho/components/tools/PdfMerger.tsx#L110-L205) - Busca textual, `<select>` categorizado e checkboxes
    - [Cards da Biblioteca](file:///caminho/components/tools/PdfMerger.tsx#L210-L295) - Seleção, botões discretos de cópia (Marca/Modelo)
    - [Dropzone & Fila de Impressão](file:///caminho/components/tools/PdfMerger.tsx#L320-L420) - Dropzone local, reordenação por Drag & Drop
  ```