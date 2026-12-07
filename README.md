# ZapTerm

Cliente de WhatsApp leve para terminal baseado no [nchat](https://github.com/d99kris/nchat) (`v5.20.39`), estendido com **suporte nativo a mouse na camada `ncurses`** e perfil de compilação enxuto focado em WhatsApp (sem navegador, sem Electron e sem processos extras).

## Motivação

O `nchat` original (escrito em C++ com `ncurses` e integrado ao protocolo multi-dispositivos do WhatsApp via `whatsmeow` em Go/cgo) entrega um consumo de memória e CPU drasticamente menor que o WhatsApp Web ou clientes Electron, mas foi desenhado exclusivamente para teclado.

O **ZapTerm** preserva exatamente a mesma arquitetura e leveza do `nchat` original, adicionando interação nativa por mouse diretamente nos componentes `ncurses` — funcionando tanto em terminais locais (Linux/macOS) quanto via SSH (como `mintty` no Windows ou `tmux`).

## O que foi adicionado sobre o `nchat v5.20.39`

Todo o suporte a mouse foi implementado diretamente em C++ usando `mousemask`, `mouseinterval(0)` e tratamento de eventos `KEY_MOUSE` via `getmouse()` no loop principal (`UiModel`) e nos diálogos modais, mantendo o mesmo footprint do binário original:

| Área da Interface | Interação com Mouse |
| :--- | :--- |
| **Barra lateral de conversas** (`UiListView`) | Clique esquerdo abre a conversa imediatamente; scroll (`BUTTON4` / `BUTTON5`) navega entre chats. |
| **Histórico de mensagens** (`UiHistoryView`) | Scroll rola o histórico; clique esquerdo seleciona a mensagem; clicar novamente na linha de um anexo ou link já selecionado abre o arquivo ou URL; clique direito (ou clique em área vazia) desmarca a seleção. |
| **Barra de status** (`UiStatusView`) | Botões clicáveis contextuais à direita: `[Emoji]`, `[Anexo]` e `[Enviar]` no modo normal; `[Desmarcar]`, `[Emoji]`, `[Anexo]` e `[Responder]` com mensagem selecionada; `[Cancelar]` e `[Salvar]` durante edição. |
| **Barra de atalhos inferior** (`UiHelpView`) | Todos os atalhos exibidos passam a ser clicáveis diretamente (incluindo `OtherCmd` para alternar páginas e ações de mensagem selecionada como `React`, `OpenFile`, `SaveFile`, `EditMsg`, `DelMsg` e `FwdMsg`). |
| **Campo de entrada** (`UiEntryView`) | Clique posiciona o cursor exatamente no caractere clicado, considerando quebra de linha (`WordWrap`). |
| **Diálogos modais** (`UiListDialog`, `UiMessageDialog`, `UiTextInputDialog`) | Clique direto nos itens das listas (emojis, busca, contatos, arquivos), rolagem com scroll, botões `[ OK ]` e `[ Cancelar ]` em confirmações e clique fora do diálogo para fechar. |

### Arquitetura das alterações

As modificações abrangem 19 arquivos em `src/` e estão documentadas também como patch isolado em [`patches/nchat-v5.20.39-mouse-support.patch`](patches/nchat-v5.20.39-mouse-support.patch):

- **`src/ui.cpp`** e **`src/uimodel.cpp`**: habilitação de `mousemask` + `mouseinterval(0)` na inicialização (`Ui::Init`) e restauração após pausa do terminal (`TerminalControlResume`), com limpeza em `Ui::Cleanup`.
- **`src/uilistview.{h,cpp}`**, **`src/uihistoryview.{h,cpp}`**, **`src/uistatusview.{h,cpp}`**, **`src/uihelpview.{h,cpp}`**, **`src/uientryview.{h,cpp}`**: rastreamento de hit-testing por linha e coluna durante o `Draw()` e exposição de consultas via **`src/uiview.{h,cpp}`**.
- **`src/uimodel.{h,cpp}`**: despacho de `KEY_MOUSE` em `UiModel::OnKeyMouse()`, liberando `m_ModelMutex` antes de invocar `KeyHandler()` para evitar deadlocks em ações compostas ou abertura de modais.
- **`src/uilistdialog.cpp`**, **`src/uimessagedialog.{h,cpp}`**, **`src/uitextinputdialog.cpp`**: suporte a clique, scroll, botões `[ OK ]` / `[ Cancelar ]` e dismiss ao clicar fora.

## Requisitos de compilação

Para compilar o binário focado em WhatsApp (sem TDLib):

- **Arch Linux:**
  ```bash
  sudo pacman -S --needed base-devel cmake go ncurses openssl sqlite file zlib libpng
  ```
- **Ubuntu / Debian:**
  ```bash
  sudo apt install build-essential cmake golang-go libncursesw5-dev libssl-dev libsqlite3-dev libmagic-dev zlib1g-dev libpng-dev
  ```

## Instalação rápida (WhatsApp-only)

Use o script [`install.sh`](install.sh), que configura o CMake desabilitando Telegram (`TDLib`) e Signal para uma compilação rápida e enxuta, executa os testes unitários (`ctest`) e instala em `~/.local/bin/nchat` sem precisar de `sudo`:

```bash
git clone https://github.com/sethssd/ZapTerm.git
cd ZapTerm
chmod +x install.sh
./install.sh
```

### Opções úteis do `install.sh`

- **Máquinas com pouca RAM livre** (evita pico de memória no `gcc`/`go build` rodando single-thread):
  ```bash
  ./install.sh --low-ram
  ```
- **Incluir também Telegram e Signal:**
  ```bash
  ./install.sh --all-protocols
  ```
- **Alterar diretório de instalação:**
  ```bash
  ./install.sh --prefix /usr/local
  ```

### Compilação manual via CMake

```bash
mkdir -p build && cd build
cmake -DHAS_WHATSAPP=ON -DHAS_TELEGRAM=OFF -DHAS_SIGNAL=OFF -DHAS_DUMMY=OFF -DCMAKE_INSTALL_PREFIX="$HOME/.local" ..
cmake --build . -j 2
ctest --output-on-failure
cmake --install .
```

## Como usar

1. Certifique-se de que `~/.local/bin` está no seu `PATH`.
2. Vincule sua conta do WhatsApp lendo o QR code no terminal:
   ```bash
   nchat --setup
   ```
3. Abra o cliente:
   ```bash
   nchat
   ```

> **Dica (instância única):** o `nchat` mantém trava na pasta `~/.config/nchat` (uma instância por vez). Se você alterna entre acesso local no Linux e remoto via SSH, vale rodar o cliente dentro de uma sessão `tmux`.

### Enviar mensagem com `Enter` (opcional)

Por padrão no `nchat`, `Enter` insere quebra de linha e `Ctrl+x` (ou clique em `[Enviar]`) envia a mensagem. Caso prefira enviar com `Enter`, ajuste `~/.config/nchat/key.conf` e `~/.config/nchat/ui.conf`:

```ini
# ~/.config/nchat/key.conf
send_msg=KEY_RETURN

# ~/.config/nchat/ui.conf
linefeed_on_enter=0
```

## Créditos e Licença

O **ZapTerm** é baseado no excelente trabalho de **Kristofer Berggren** no projeto [d99kris/nchat](https://github.com/d99kris/nchat) (`v5.20.39`). A documentação completa do projeto original foi preservada em [`doc/UPSTREAM_README.md`](doc/UPSTREAM_README.md).

- Código-fonte do `nchat` e modificações de UI: licença **MIT** ([`LICENSE`](LICENSE)).
- Distribuição combinada com o backend do WhatsApp (`whatsmeow`): sujeita à licença **GNU GPL v3** ([`LICENSE.GPL-3.0`](LICENSE.GPL-3.0)).
