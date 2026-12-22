<div align="center">

  <img src="Banner%20Setlist%20Queue%20(v3)%20claude%20v2.png" alt="Setlist Queue Banner" width="760" />

  <br /><br />

  <img src="Logo_Setlist_Queue%20(v11)%20claude%20v13.png" alt="Setlist Queue Logo" width="140" />

  <h1>Setlist Queue</h1>

  <p>
    Extensão gratuita para <strong>Gig Performer</strong> (Windows x64) com interface web moderna, sensível ao toque e focada em uso ao vivo.
  </p>

  <p>
    <strong>Windows x64</strong> · <strong>Gig Performer v4.7+</strong> · <strong>Licença GPL-3.0</strong>
  </p>

</div>

## Sobre o Projeto

O **Setlist Queue** exibe o setlist atual do Gig Performer em uma janela leve, personalizável e pensada para facilitar a troca rápida de músicas e *Song Parts* no palco — com mouse, teclado, touchscreen ou pedais MIDI.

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
