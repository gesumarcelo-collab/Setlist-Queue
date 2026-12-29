#include "LibMain.h"
#include "webcontent.h"

#include <array>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

namespace
{
constexpr int kNoOverride = -1000000;
constexpr char kQuote = '"';
constexpr char kSlash = '\\';

using WebViewPtr = std::unique_ptr<choc::ui::WebView>;
using WindowPtr = std::unique_ptr<choc::ui::DesktopWindow>;
using CharBuf8 = std::array<char, 8>;
using IntPair = std::pair<int, int>;

LibMain *gInstance = nullptr;

#ifdef _WIN32
void pinCurrentDllInMemory()
{
    static bool pinned = false;
    if (pinned)
        return;

    HMODULE hm = nullptr;
    if (GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCSTR>(&pinCurrentDllInMemory),
            &hm))
    {
        pinned = true;
    }
}
#endif

std::string qStr(const std::string &s)
{
    std::string r;
    r.reserve(s.size() + 2);
    r.push_back(kQuote);
    r += s;
    r.push_back(kQuote);
    return r;
}

std::string jsonEscape(const std::string &s)
{
    std::string out;
    out.reserve(s.size() + 8);
    const std::size_t n = s.size();
    std::size_t i = 0;
    while (i < n)
    {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        switch (c)
        {
        case '"':  out.push_back(kSlash); out.push_back(kQuote); ++i; break;
        case '\\': out.push_back(kSlash); out.push_back(kSlash); ++i; break;
        case '\n': out.push_back(kSlash); out.push_back('n');    ++i; break;
        case '\r': out.push_back(kSlash); out.push_back('r');    ++i; break;
        case '\t': out.push_back(kSlash); out.push_back('t');    ++i; break;
        case '\b': out.push_back(kSlash); out.push_back('b');    ++i; break;
        case '\f': out.push_back(kSlash); out.push_back('f');    ++i; break;
        default:
            if (c < 0x20)
            {
                CharBuf8 buf{};
                std::snprintf(buf.data(), buf.size(), "%cu%04x", kSlash, c);
                out += buf.data();
                ++i;
            }
            else if (c < 0x80)
            {
                out.push_back(static_cast<char>(c));
                ++i;
            }
            else if ((c & 0xE0) == 0xC0 && i + 1 < n &&
                     (static_cast<unsigned char>(s[i + 1]) & 0xC0) == 0x80)
            {
                out.push_back(s[i]);
                out.push_back(s[i + 1]);
                i += 2;
            }
            else if ((c & 0xF0) == 0xE0 && i + 2 < n &&
                     (static_cast<unsigned char>(s[i + 1]) & 0xC0) == 0x80 &&
                     (static_cast<unsigned char>(s[i + 2]) & 0xC0) == 0x80)
            {
                out.push_back(s[i]);
                out.push_back(s[i + 1]);
                out.push_back(s[i + 2]);
                i += 3;
            }
            else if ((c & 0xF8) == 0xF0 && i + 3 < n &&
                     (static_cast<unsigned char>(s[i + 1]) & 0xC0) == 0x80 &&
                     (static_cast<unsigned char>(s[i + 2]) & 0xC0) == 0x80 &&
                     (static_cast<unsigned char>(s[i + 3]) & 0xC0) == 0x80)
            {
                out.push_back(s[i]);
                out.push_back(s[i + 1]);
                out.push_back(s[i + 2]);
                out.push_back(s[i + 3]);
                i += 4;
            }
            else
            {
                // Byte inválido em UTF-8 (ex.: acento Windows-1252 isolado): escapa como \u00XX
                CharBuf8 buf{};
                std::snprintf(buf.data(), buf.size(), "%cu%04x", kSlash, c);
                out += buf.data();
                ++i;
            }
        }
    }
    return out;
}

std::filesystem::path settingsFile()
{
    std::filesystem::path dir;
    try
    {
#ifdef _WIN32
        if (const wchar_t *appData = _wgetenv(L"APPDATA"))
            dir = std::filesystem::path(appData);
#endif
        if (dir.empty())
            dir = std::filesystem::temp_directory_path();
        dir /= "SetlistQueue";
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
    }
    catch (...)
    {
    }
    return dir / "settings.json";
}

std::string readTextFile(const std::filesystem::path &p)
{
    try
    {
        std::ifstream in(p, std::ios::binary);
        if (!in)
            return {};
        return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }
    catch (...)
    {
        return {};
    }
}

bool writeTextFile(const std::filesystem::path &p, const std::string &text)
{
    try
    {
        auto tmp = p;
        tmp += ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            if (!out)
                return false;
            out.write(text.data(), static_cast<std::streamsize>(text.size()));
        }
        std::filesystem::rename(tmp, p);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

int parseIntView(const choc::value::ValueView &v, int fallback)
{
    try
    {
        if (v.isInt32())
            return v.getInt32();
        if (v.isInt64())
            return static_cast<int>(v.getInt64());
        if (v.isFloat32())
            return static_cast<int>(v.getFloat32());
        if (v.isFloat64())
            return static_cast<int>(v.getFloat64());
        if (v.isString())
            return std::stoi(std::string(v.getString()));
    }
    catch (...)
    {
    }
    return fallback;
}

int intArg(const choc::value::ValueView &args, int fallback)
{
    try
    {
        if (args.isArray())
        {
            for (const auto &item : args)
                return parseIntView(item, fallback);
        }
    }
    catch (...)
    {
    }
    return fallback;
}

IntPair twoIntArgs(const choc::value::ValueView &args)
{
    int a = -1;
    int b = 0;
    try
    {
        if (args.isArray())
        {
            int count = 0;
            for (const auto &item : args)
            {
                if (count == 0 && item.isArray())
                {
                    int sub = 0;
                    for (const auto &subItem : item)
                    {
                        if (sub == 0)
                            a = parseIntView(subItem, -1);
                        else if (sub == 1)
                            b = parseIntView(subItem, 0);
                        ++sub;
                    }
                    break;
                }
                if (count == 0)
                    a = parseIntView(item, -1);
                else if (count == 1)
                    b = parseIntView(item, 0);
                ++count;
            }
        }
    }
    catch (...)
    {
    }
    return {a, b};
}

std::string stringArg(const choc::value::ValueView &args)
{
    try
    {
        if (args.isArray())
        {
            for (const auto &item : args)
            {
                if (item.isString())
                    return std::string(item.getString());
                break;
            }
        }
    }
    catch (...)
    {
    }
    return {};
}

extern "C" void gpScriptOpen(GPRuntimeEngine *)
{
    if (gInstance)
        gInstance->openWindow();
}

extern "C" void gpScriptNext(GPRuntimeEngine *)
{
    if (gInstance)
        gInstance->triggerStepCommand(1);
}

extern "C" void gpScriptPrev(GPRuntimeEngine *)
{
    if (gInstance)
        gInstance->triggerStepCommand(-1);
}

ExternalAPI_GPScriptFunctionDefinition gScriptFunctions[] = {
    {"Open", "", "", "Abre a janela Setlist Queue", gpScriptOpen},
    {"Next", "", "", "Avanca para a proxima musica da fila", gpScriptNext},
    {"Prev", "", "", "Volta para a musica anterior da fila", gpScriptPrev}
};
} // namespace

LibMain::~LibMain()
{
    shuttingDown = true;
    if (gInstance == this)
        gInstance = nullptr;
    destroyWindow();
}

void LibMain::Initialization()
{
    gInstance = this;
    registerCallback("OnSongChanged");
    registerCallback("OnSongPartChanged");
    registerCallback("OnSetlistChanged");
    registerCallback("OnWidgetValueChanged");

    listenForWidget("SetlistQueue", true);
    listenForWidget("SetlistQueueOpen", true);
    listenForWidget("SetlistQueueNext", true);
    listenForWidget("SetlistQueuePrev", true);
}

void LibMain::OnClose()
{
    shuttingDown = true;
    unregisterCallback("OnSongChanged");
    unregisterCallback("OnSongPartChanged");
    unregisterCallback("OnSetlistChanged");
    unregisterCallback("OnWidgetValueChanged");
    destroyWindow();
}

std::string LibMain::GetProductDescription()
{
    return std::string("<Library><Product Name=") + qStr("SetlistQueue") +
           " Version=" + qStr("1.6.0") +
           " BuildDate=" + qStr(__DATE__) +
           "></Product><Description>Setlist Queue com busca e widgets</Description></Library>";
}

int LibMain::GetMenuCount()
{
    return 1;
}

std::string LibMain::GetMenuName(int)
{
    return "Setlist Queue";
}

void LibMain::InvokeMenu(int)
{
    if (!shuttingDown)
        openWindow();
}

int LibMain::RequestGPScriptFunctionSignatureList(GPScript_AllowedLocations,
                                                  ExternalAPI_GPScriptFunctionDefinition **list)
{
    *list = gScriptFunctions;
    return static_cast<int>(sizeof(gScriptFunctions) / sizeof(gScriptFunctions));
}

void LibMain::triggerStepCommand(int delta)
{
    if (shuttingDown)
        return;

    if (webview && !closedByUser)
    {
        pendingStep.store(delta);
        return;
    }

    const int count = getSongCount();
    if (count <= 0)
        return;

    int cur = getCurrentSongIndex();
    int target = (cur < 0) ? (delta > 0 ? 0 : count - 1) : (cur + delta);
    if (target < 0)
        target = 0;
    if (target >= count)
        target = count - 1;

    if (!inSetlistMode())
        switchToSetlistView();
    switchToSong(target, 0);
}

void LibMain::OnWidgetValueChanged(const std::string &widgetName, double newValue)
{
    if (shuttingDown || newValue < 0.5)
        return;

    if (widgetName == "SetlistQueue" || widgetName == "SetlistQueueOpen")
    {
        openWindow();
    }
    else if (widgetName == "SetlistQueueNext")
    {
        triggerStepCommand(1);
    }
    else if (widgetName == "SetlistQueuePrev")
    {
        triggerStepCommand(-1);
    }
}

void LibMain::OnSongChanged(int, int newIndex)
{
    if (!shuttingDown)
        pushState(newIndex, kNoOverride);
}

void LibMain::OnSongPartChanged(int, int newIndex)
{
    if (!shuttingDown)
        pushState(kNoOverride, newIndex);
}

void LibMain::OnSetlistChanged(const std::string &newSetlistName)
{
    if (shuttingDown)
        return;
    setlistName = newSetlistName;
    pushState(kNoOverride, kNoOverride);
}

std::string LibMain::buildStateJson(int songOverride, int partOverride)
{
    int count = getSongCount();
    if (count < 0)
        count = 0;

    const int current = (songOverride != kNoOverride) ? songOverride : getCurrentSongIndex();
    const int currentPart = (partOverride != kNoOverride) ? partOverride : getCurrentSongpartIndex();
    const int step = pendingStep.exchange(0);

    std::string j = "{" + qStr("setlist") + ":" + qStr(jsonEscape(setlistName)) +
                    "," + qStr("current") + ":" + std::to_string(current) +
                    "," + qStr("currentPart") + ":" + std::to_string(currentPart) +
                    "," + qStr("step") + ":" + std::to_string(step) +
                    "," + qStr("songs") + ":[";

    for (int i = 0; i < count; ++i)
{
if (i > 0)
j += ',';
j += "{" + qStr("i") + ":" + std::to_string(i) +
"," + qStr("n") + ":" + qStr(jsonEscape(getSongName(i))) +
"," + qStr("parts") + ":[";
int pCount = getSongpartCount(i);
if (pCount < 0)
pCount = 0;
for (int p = 0; p < pCount; ++p)
{
if (p > 0)
j += ',';
j += "{" + qStr("i") + ":" + std::to_string(p) +
"," + qStr("n") + ":" + qStr(jsonEscape(getSongpartName(i, p))) + "}";
}
j += "]}";
}
j += "]}";
return j;
}
void LibMain::pushState(int songOverride, int partOverride)
{
if (shuttingDown || !webview || closedByUser)
return;
try
{
webview->evaluateJavascript("window.gpPush&&window.gpPush(" + buildStateJson(songOverride, partOverride) + ");");
}
catch (...)
{
}
}
void LibMain::destroyWindow()
{
try
{
if (window)
{
window->windowClosed = nullptr;
window->setVisible(false);
}
if (shuttingDown)
{
webview.release();
window.release();
}
else
{
webview.reset();
window.reset();
}
}
catch (...)
{
webview.release();
window.release();
}
closedByUser = false;
}
void LibMain::openWindow()
{
if (shuttingDown)
return;
#ifdef _WIN32
pinCurrentDllInMemory();
#endif
if (window && closedByUser)
destroyWindow();
if (window)
{
window->setVisible(true);
window->toFront();
return;
}
try
{
webview = WebViewPtr(new choc::ui::WebView());
}
catch (...)
{
webview.reset();
}
if (!webview || webview->getViewHandle() == nullptr)
{
#ifdef _WIN32
MessageBoxA(nullptr, "WebView2 Runtime nao encontrado no Windows. Instale o Microsoft Edge WebView2 Runtime.", "Setlist Queue", MB_OK | MB_ICONERROR);
#endif
webview.reset();
return;
}
webview->bind("gp_getState", [this](const choc::value::ValueView &) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("{}");
return choc::value::createString(buildStateJson(kNoOverride, kNoOverride));
});
webview->bind("gp_selectSong", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("0");
const int idx = intArg(args, -1);
if (idx >= 0 && idx < getSongCount())
{
if (!inSetlistMode())
switchToSetlistView();
switchToSong(idx, 0);
}
return choc::value::createString("1");
});
webview->bind("gp_selectSongPart", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("0");
const auto [songIdx, partIdx] = twoIntArgs(args);
if (songIdx >= 0 && songIdx < getSongCount())
{
if (!inSetlistMode())
switchToSetlistView();
const int maxParts = getSongpartCount(songIdx);
const int safePart = (partIdx >= 0 && partIdx < maxParts) ? partIdx : 0;
switchToSong(songIdx, safePart);
}
return choc::value::createString("1");
});
webview->bind("gp_loadSettings", [this](const choc::value::ValueView &) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("{}");
return choc::value::createString(readTextFile(settingsFile()));
});
webview->bind("gp_saveSettings", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("0");
const auto text = stringArg(args);
if (!text.empty())
writeTextFile(settingsFile(), text);
return choc::value::createString("1");
});
webview->bind("gp_setAlwaysOnTop", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown || !window)
return choc::value::createString("0");
const std::string val = stringArg(args);
const bool topmost = (val != "0" && val != "false");
#ifdef _WIN32
if (HWND hwnd = (HWND) window->getWindowHandle())
SetWindowPos(hwnd, topmost ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
#endif
return choc::value::createString(topmost ? "1" : "0");
});
webview->bind("gp_openUrl", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("0");
const std::string url = stringArg(args);
if (url.rfind("https://", 0) != 0 && url.rfind("http://", 0) != 0)
return choc::value::createString("0");
#ifdef _WIN32
ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
#endif
return choc::value::createString("1");
});
webview->bind("gp_getMidiOutDevices", [this](const choc::value::ValueView &) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("[]");
std::string out = "[";
const int count = getMidiOutDeviceCount();
for (int i = 0; i < count; ++i)
{
if (i > 0)
out += ',';
out += qStr(jsonEscape(getMidiOutDeviceName(i)));
}
out += "]";
return choc::value::createString(out);
});
webview->bind("gp_sendMidiEvents", [this](const choc::value::ValueView &args) -> choc::value::Value {
if (shuttingDown)
return choc::value::createString("{\"ok\":0,\"err\":0}");
const std::string payload = stringArg(args);
int okCount = 0;
int errCount = 0;
const int devCount = getMidiOutDeviceCount();
std::vector<std::string> availDevices;
availDevices.reserve(devCount > 0 ? static_cast<std::size_t>(devCount) : 0);
for (int i = 0; i < devCount; ++i)
availDevices.push_back(getMidiOutDeviceName(i));
std::size_t pos = 0;
while (pos < payload.size())
{
std::size_t nl = payload.find('\n', pos);
std::string line = (nl == std::string::npos) ? payload.substr(pos) : payload.substr(pos, nl - pos);
pos = (nl == std::string::npos) ? payload.size() : nl + 1;
if (!line.empty() && line.back() == '\r')
line.pop_back();
if (line.empty())
continue;
std::vector<std::string> parts;
std::size_t p = 0;
while (true)
{
std::size_t tab = line.find('\t', p);
if (tab == std::string::npos)
{
parts.push_back(line.substr(p));
break;
}
parts.push_back(line.substr(p, tab - p));
p = tab + 1;
}
if (parts.size() < 5)
{
++errCount;
continue;
}
const std::string &devName = parts[0];
const std::string &typeStr = parts[1];
int num = 0, val = 0, ch = 1;
try
{
num = std::stoi(parts[2]);
val = std::stoi(parts[3]);
ch = std::stoi(parts[4]);
}
catch (...)
{
++errCount;
continue;
}
if (devName.empty())
{
++errCount;
continue;
}
if (num < 0) num = 0;
if (num > 127) num = 127;
if (val < 0) val = 0;
if (val > 127) val = 127;
if (ch < 1) ch = 1;
if (ch > 16) ch = 16;
const bool devExists = std::find(availDevices.begin(), availDevices.end(), devName) != availDevices.end();
if (!devExists)
{
++errCount;
continue;
}
try
{
const unsigned char statusByte = static_cast<unsigned char>((typeStr == "pc" ? 0xC0 : 0xB0) | ((ch - 1) & 0x0F));
if (typeStr == "pc")
{
const unsigned char bytes[2] = {statusByte, static_cast<unsigned char>(num & 0x7F)};
gigperformer::sdk::GPMidiMessage msg(reinterpret_cast<const char *>(bytes), 2);
sendMidiMessageToMidiOutDevice(devName, msg);
}
else
{
const unsigned char bytes[3] = {statusByte, static_cast<unsigned char>(num & 0x7F), static_cast<unsigned char>(val & 0x7F)};
gigperformer::sdk::GPMidiMessage msg(reinterpret_cast<const char *>(bytes), 3);
sendMidiMessageToMidiOutDevice(devName, msg);
}
++okCount;
}
catch (...)
{
++errCount;
}
}
return choc::value::createString("{\"ok\":" + std::to_string(okCount) + ",\"err\":" + std::to_string(errCount) + "}");
});
window = WindowPtr(new choc::ui::DesktopWindow(choc::ui::Bounds{120, 80, 460, 760}));
window->setWindowTitle("Setlist Queue");
window->setResizable(true);
window->setMinimumSize(280, 320);
window->windowClosed = [this] {
closedByUser = true;
#ifdef _WIN32
if (window)
ShowWindow((HWND) window->getWindowHandle(), SW_HIDE);
#endif
};
window->setContent(webview->getViewHandle());
const std::string html((const char *) kWebContent, kWebContentSize);
webview->setHTML(html);
window->setVisible(true);
window->toFront();
#ifdef _WIN32
if (HWND hwnd = (HWND) window->getWindowHandle())
SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
#endif
}
namespace gigperformer
{
namespace sdk
{
GigPerformerAPI *CreateGPExtension(LibraryHandle handle)
{
return new LibMain(handle);
}
} // namespace sdk
} // namespace gigperformer
