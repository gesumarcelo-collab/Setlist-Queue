<div align="center">

  <img src="Banner_Setlist_Queue_v6.png" alt="Setlist Queue Banner" width="760" />

  <br /><br />

  <img src="Logo_Setlist_Queue%20(v11)%20claude%20v13.png" alt="Setlist Queue Logo" width="140" />

  <h1>Setlist Queue</h1>

  <p>
    Free <strong>Gig Performer</strong> extension (Windows x64) with a modern, touch-friendly web UI built for live performance.<br />
    Extensão gratuita para <strong>Gig Performer</strong> (Windows x64) com interface web moderna, sensível ao toque e focada em uso ao vivo.
  </p>

  <p>
    <strong>Windows x64</strong> · <strong>Gig Performer v4.7+</strong> · <strong>License GPL-3.0</strong>
  </p>

  <p>
    <a href="#english">English</a> · <a href="#portugues">Português</a>
  </p>

</div>

---

<a name="english"></a>

## About the Project

**Setlist Queue** displays your current Gig Performer setlist in a lightweight, customizable window designed for fast song and *Song Part* switching on stage — using mouse, keyboard, touchscreen, or MIDI pedals.

<p align="center">
  <img src="setlist_queue_print_no_background.png" alt="Setlist Queue Interface" width="680" />
</p>

## Features

- **Song & Song Part Selection:** click or tap to activate. Songs with 2 or more parts expand downward with part buttons, and right-clicking opens a quick parts menu.
- **Responsive Layout:** on wider windows, songs are arranged in vertically filled columns; on narrow windows, **Search**, **↺ Order**, **Style**, and **Help** collapse into the **⋮** menu.
- **Always on Top (Pin):** starts enabled (blue) to keep the window floating above others — toggle it on or off anytime.
- **Quick Search (🔍):** filter songs by name using a physical keyboard or the built-in on-screen virtual keyboard.
- **Saved Lists & Reordering:** drag songs using the `⋮⋮` handle, and save, apply, update, or delete (with confirmation) named lists available across any project. The active list name is displayed centered at the top. Use **↺ Order** to return to the original Gig Performer order.
- **Visual Customization (Song List & Clock):**
  - Text and background colors with an **18-color preset palette** + **More colors...** button for the full system color picker.
  - **Font** and **size (`Tam.`)** controls with **−** / **+** buttons or direct numeric input.
  - Independent **Default** buttons for **Song List** and **Clock**, plus **Clear individual styles**.
- **Single or Batch Editing:** with the **Style** panel open, check the card checkboxes (or use **Ctrl + Click** / **Shift + Click** for range selection). Click **Configure style** or the settings icon on any selected song to apply changes — or reset to **Default** — across all selected songs at once.
- **Keyboard & MIDI Control (Widgets):** use `↑` / `↓` (`PageUp` / `PageDown`) or map Global Rackspace widgets.

## Widgets (Global Rackspace)

To control the extension from a MIDI pedal or a Gig Performer panel button, create a widget in your **Global Rackspace** and set its **OSC/GPScript Name** to one of the following:

| Widget (`OSC/GPScript Name`) | Action |
| --- | --- |
| `SetlistQueue` | Opens the Setlist Queue window |
| `SetlistQueueNext` | Advances to the next part or song |
| `SetlistQueuePrev` | Goes back to the previous part or song |

## Installation (Windows x64)

1. Download `SetlistQueue.dll` from the **Releases** tab (or the latest **Actions** artifact).
2. Copy `SetlistQueue.dll` into the Gig Performer extensions folder:
   ```text
   C:\Users\Public\Documents\Gig Performer\Extensions
   ```
3. Make sure **Microsoft Edge WebView2 Runtime** is installed (included by default on updated Windows 10/11).
4. Restart Gig Performer and open it from **Extensions → Setlist Queue**.

## Building

The Windows x64 build is automated via **GitHub Actions** (`.github/workflows/build.yml`):
- Clones the official `gp-sdk` and updates `GPSDK_VERSION` to `60`.
- Configures and builds using CMake, Ninja, and MSVC x64 (`Release`).
- Outputs `build/out/SetlistQueue.dll`.

### Technologies Used
- **C++17** + **Win32 API**
- **[gp-sdk](https://github.com/gigperformer/gp-sdk)** (official Gig Performer SDK)
- **[Tracktion/CHOC](https://github.com/Tracktion/choc/)** (header-only WebView and DesktopWindow utilities)
- Pure **HTML, CSS, and JavaScript** embedded into the binary

## Support the Project

**Setlist Queue** is free. If this extension makes your life better on stage and in the studio, please consider supporting the development of this project:

Click here to open the support page. It's safe and quick!

- **Ko-fi (international / card):** [Support on Ko-fi](https://ko-fi.com/canalmetamusica)
- **PIX (Brazil):** scan the QR Code below with your banking app:

<p align="center">
  <img src="QR%20Code%20para%20receber%20PIX.jpeg" alt="PIX QR Code" width="220" />
</p>

<p align="center">
  <strong>Your support is very valuable to this project! Thank you!</strong>
</p>

## License

Distributed under the **GPL-3.0** license. See [`LICENSE.md`](LICENSE.md) for more details.

## Credits

- Built on top of the [`gp-basic-songchooser`](https://github.com/daveboulden/gp-basic-songchooser) example project (Dave Boulden / Boulden Digital), under the GPL-3.0 license.
- [`gp-sdk`](https://github.com/gigperformer/gp-sdk) — Gig Performer Official SDK.
- [`Tracktion/choc`](https://github.com/Tracktion/choc/) — header-only library for WebView2 and utilities.

---

<a name="portugues"></a>

## Sobre o Projeto

O **Setlist Queue** exibe o setlist atual do Gig Performer em uma janela leve, personalizável e pensada para facilitar a troca rápida de músicas e *Song Parts* no palco — com mouse, teclado, touchscreen ou pedais MIDI.

<p align="center">
  <img src="setlist_queue_print_no_background.png" alt="Interface do Setlist Queue" width="680" />
</p>

## Recursos

- **Seleção de Músicas e Song Parts:** clique ou toque para ativar. Músicas com 2 ou mais partes expandem o card para baixo com os botões das partes, e o botão direito abre o menu rápido.
- **Layout Responsivo:** em janelas largas, as músicas são organizadas em colunas preenchidas verticalmente; em janelas estreitas, os botões **Buscar**, **↺ Ordem**, **Estilo** e **Ajuda** ficam recolhidos no menu **⋮**.
- **Sempre no Topo (Pin):** já inicia ativado (azul), mantendo a janela sobreposta às outras — podendo ser fixada ou desafixada a qualquer momento.
- **Busca Rápida (🔍):** filtre músicas pelo nome usando teclado físico ou o teclado virtual na tela.
- **Listas Salvas e Reordenação:** arraste músicas pela alça `⋮⋮`, salve, aplique, atualize ou exclua (com confirmação) listas nomeadas disponíveis em qualquer projeto. O nome da lista ativa aparece centralizado no topo. Use **↺ Ordem** para voltar à sequência original do Gig Performer.
- **Personalização Visual (Lista de Músicas e Relógio):**
  - Cores de texto e fundo com **paleta de 18 cores predefinidas** + botão **Mais cores...** para o seletor completo do sistema.
  - Escolha de **fonte** e **tamanho (`Tam.`)** com botões **−** / **+** ou digitação direta.
  - Controles e botões **Padrão** independentes para **Lista de Músicas** e **Relógio**, além de **Limpar estilos individuais**.
- **Edição Individual ou em Lote:** com o painel **Estilo** aberto, marque os checkboxes dos cards (ou use **Ctrl + Clique** / **Shift + Clique** para selecionar intervalos). Clique em **Configurar estilo** ou no ícone de ajustes de qualquer música marcada para aplicar as mudanças — ou restaurar o **Padrão** — em todas de uma vez.
- **Controle por Teclado e MIDI (Widgets):** use as setas `↑` / `↓` (`PageUp` / `PageDown`) ou associe widgets do Global Rackspace.

## Widgets (Global Rackspace)

Para controlar a extensão via pedal MIDI ou botão no painel do Gig Performer, crie um widget no **Global Rackspace** e preencha **OSC/GPScript Name** com um dos nomes abaixo:

| Widget (`OSC/GPScript Name`) | Ação |
| --- | --- |
| `SetlistQueue` | Abre a janela Setlist Queue |
| `SetlistQueueNext` | Avança para a próxima parte ou música |
| `SetlistQueuePrev` | Volta para a parte ou música anterior |

## Instalação (Windows x64)

1. Baixe o arquivo `SetlistQueue.dll` na aba **Releases** (ou no artifact mais recente de **Actions**).
2. Copie `SetlistQueue.dll` para a pasta de extensões do Gig Performer:
   ```text
   C:\Users\Public\Documents\Gig Performer\Extensions
   ```
3. Certifique-se de ter o **Microsoft Edge WebView2 Runtime** instalado (já vem por padrão no Windows 10/11 atualizados).
4. Reinicie o Gig Performer e abra pelo menu **Extensions → Setlist Queue**.

## Compilação

O build para Windows x64 é automatizado via **GitHub Actions** (`.github/workflows/build.yml`):
- Clona o `gp-sdk` oficial e atualiza `GPSDK_VERSION` para `60`.
- Configura e compila com CMake, Ninja e MSVC x64 (`Release`).
- Gera `build/out/SetlistQueue.dll`.

### Tecnologias Utilizadas
- **C++17** + **Win32 API**
- **[gp-sdk](https://github.com/gigperformer/gp-sdk)** (SDK oficial do Gig Performer)
- **[Tracktion/CHOC](https://github.com/Tracktion/choc/)** (WebView e DesktopWindow, header-only)
- **HTML, CSS e JavaScript** puros embutidos no binário

## Apoie o Projeto

O **Setlist Queue** é gratuito. Se essa extensão melhora sua vida nos palcos e no estúdio, considere apoiar o desenvolvimento desse projeto:

Clique aqui para abrir a página de apoio. É seguro e rápido!

- **Ko-fi (internacional / cartão):** [Apoiar no Ko-fi](https://ko-fi.com/canalmetamusica)
- **PIX (Brasil):** aponte a câmera do app do seu banco para o QR Code abaixo:

<p align="center">
  <img src="QR%20Code%20para%20receber%20PIX.jpeg" alt="QR Code PIX" width="220" />
</p>

<p align="center">
  <strong>Seu apoio é muito valioso para esse projeto! Obrigado!</strong>
</p>

## Licença

Distribuído sob a licença **GPL-3.0**. Consulte o arquivo [`LICENSE.md`](LICENSE.md) para mais detalhes.

## Créditos

- Desenvolvido sobre a base de exemplo [`gp-basic-songchooser`](https://github.com/daveboulden/gp-basic-songchooser) (Dave Boulden / Boulden Digital), sob licença GPL-3.0.
- [`gp-sdk`](https://github.com/gigperformer/gp-sdk) — Gig Performer Official SDK.
- [`Tracktion/choc`](https://github.com/Tracktion/choc/) — biblioteca header-only para WebView2 e utilitários.
