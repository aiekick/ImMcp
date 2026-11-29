# ImMcp Documentation

ImMcp is an MCP server (Model Context Protocol) inside a Dear ImGui application. An MCP client sees the app
(`ui_tree`, `capture`, `logs`) and drives it (`click`, `move`, `drag`, `wheel`, `key`, `text`), and the app can add
its own tools.

<details open><summary><h2>Integration :</h2></summary><blockquote>

### Build

ImMcp is a static library, C++11, built by its `CMakeLists.txt` :

- the project must give a target named `imgui` : ImMcp builds it with `IMGUI_ENABLE_TEST_ENGINE` (the hooks imgui calls
  for every widget, implemented by `immcp_recorder.cpp`), and links it publicly
- `IMGUI_ENABLE_TEST_ENGINE` is also a public define of the `immcp` target
- on Windows it links `ws2_32` (the sockets)

```cmake
add_subdirectory(3rdparty/ImMcp)
target_compile_definitions(immcp PRIVATE -DCUSTOM_IMMCP_GPU_PROVIDER_INCLUDE="${CMAKE_CURRENT_SOURCE_DIR}/src/MyGpuProvider.hpp")
target_link_libraries(myApp PRIVATE immcp)
```

> [!IMPORTANT]
> Every library that draws widgets with its own imgui calls (a file dialog, a node editor...) must be built with
> `IMGUI_ENABLE_TEST_ENGINE` too, else its widgets reach `ui_tree` without their labels.

### The frame

```cpp
immcp::Server server;
server.init("myApp");                    // after ImGui::CreateContext : installs the widgets recorder, declares the tools
server.start(7811, "auto");              // the server listens from there

// each frame
backend new frames (ImGui_ImplXXX_NewFrame)
server.beginFrame();                     // runs the calls of the clients, plays the inputs
ImGui::NewFrame();
... the ui ...
ImGui::Render();
... render the main window ...
server.endFrame(framebufferWidth, framebufferHeight);  // answers the captures, before the swap

server.unit();                           // before ImGui::DestroyContext
```

- `beginFrame` goes after the backend new frames : the inputs of the client are queued after the real ones
- `endFrame` goes after the render of the main window and before its swap : the captures read the back buffer
- `init` without `start` is fine : the recorder runs, the server stays closed (an app starts it on a command line option)

</blockquote></details>

<details open><summary><h2>The Server api :</h2></summary><blockquote>

| Method | |
|---|---|
| `bool init(const std::string& aName)` | installs the recorder in the current imgui context, declares the tools ; aName is the server name the client reads |
| `void unit()` | stops the server, uninstalls the recorder |
| `bool start(uint16_t aPort, const std::string& aToken)` | aToken empty or `"auto"` : a fresh one ; aPort 0 : a free port ; false with `getLastError()` |
| `void stop()` | the pending calls are cancelled (their clients are told), the real mouse is back |
| `bool isRunning() const` | |
| `uint16_t getPort() const` | the port, the one chosen by the system with 0 |
| `const std::string& getToken() const` | the token the client must give |
| `const std::string& getLastError() const` | why the last start failed |
| `bool addTool(const ez::mcp::Tool& aTool)` | a tool of the app (see below) |
| `void addLog(const std::string& aText)` | a message for the logs tool, from any thread |
| `std::string getLogs(size_t aCount, const std::string& aFilter) const` | the aCount last messages holding aFilter, oldest first |
| `void beginFrame()` | see the frame |
| `void endFrame(int32_t aFramebufferWidth, int32_t aFramebufferHeight)` | see the frame |

</blockquote></details>

<details open><summary><h2>Security :</h2></summary><blockquote>

- the server listens on 127.0.0.1 only
- every request must carry `Authorization: Bearer <token>`, the token has at least 32 visible characters and no space
  (`"auto"` makes one, read it with `getToken()`)
- a request carrying an `Origin` header (a web page) is refused
- to reach the app from another machine, use a tunnel (ssh -L / -R) : the token is still asked

</blockquote></details>

<details open><summary><h2>Connecting a client :</h2></summary><blockquote>

The transport is the MCP "streamable HTTP" one, with JSON answers : one `POST /mcp` per message.

- url : `http://127.0.0.1:<port>/mcp`
- header : `Authorization: Bearer <token>`

Any MCP client configured with this url and this header sees the tools. By hand, with curl :

```bash
curl -s http://127.0.0.1:7811/mcp -H "Authorization: Bearer <token>" -H "Content-Type: application/json" \
     -d '{"jsonrpc":"2.0","id":1,"method":"initialize","params":{"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"curl","version":"1"}}}'
curl -s http://127.0.0.1:7811/mcp -H "Authorization: Bearer <token>" -H "Content-Type: application/json" \
     -d '{"jsonrpc":"2.0","id":2,"method":"tools/call","params":{"name":"click","arguments":{"target":{"label":"Click me"}}}}'
```

A `tools/call` waits until the next `beginFrame` of the app (5 s at most) : an app that does not draw frames does not answer.

</blockquote></details>

<details open><summary><h2>The tools :</h2></summary><blockquote>

### ui_tree

The widgets of the last frame, one JSON object per line :

```json
{"id":"0x04D9E83E","label":"Click me","window":"ImMcp Demo","rect":[48,67,64,19],"visible":true,"hovered":false,"active":false,"main":true}
```

- `id` : the imgui id, usable as a target
- `label` : the visible part of the label (without its `##` part)
- `rect` : `[x, y, w, h]` in the pixels of the main window, from its top left corner (the coordinates of a capture)
- `visible` : inside the clip rect of its window
- `main` : false when its window is torn off into its own native window (the viewports)

Arguments : `label` and `window` keep the widgets whose label / window name holds the text ; `all` adds the widgets
without label and the hidden ones.

### capture

A PNG of the main window, taken once the next frame is rendered. `rect` `[x, y, w, h]` keeps a part of it.

- needs a `GpuProvider` (see below) : without one, the tool answers an error
- the windows torn off into their own native window are not in it

### logs

The last messages of the app, oldest first, numbered from the start : `#12 the button was clicked 2 times`.
`count` (50 by default) and `filter` (a part of the text). The last 2000 messages are kept.

### click, move, drag, wheel

The mouse on a target :

| Target | |
|---|---|
| `{"x": 120, "y": 40}` | a point in the pixels of the main window (as in a capture) |
| `{"id": "0x04D9E83E"}` | a widget id from `ui_tree` |
| `{"label": "Click me", "window": "ImMcp Demo", "index": 0}` | a visible label ; window (a part of its name) and index only to choose between several |

A label target takes the widgets whose label is equal to it, else the ones holding it (a label often starts with an icon glyph).

- `click` : `target`, `button` (`left` by default, `right`, `middle`), `double`
- `move` : `target` (a hover)
- `drag` : `from`, `to`, `button`
- `wheel` : `target` (where the mouse is without one), `dy` (+1 = up), `dx`

The inputs are played one step per frame (imgui reads a state : a click is a press in a frame, a release in the next one),
and the tool answers once the last step is played. The injected mouse stays where it went (given again at each frame)
until the real mouse moves. With the viewports, the mouse also gives the viewport under it.

### key, text

- `key` : `key` by its imgui name (`Enter`, `Escape`, `Tab`, `Backspace`, `Delete`, `A`, `F1`, `LeftArrow`, `Home`...),
  `modifiers` held around it : `["ctrl", "shift", "alt", "super"]`
- `text` : `text`, utf-8, typed into the widget that has the keyboard (click an input field first)

</blockquote></details>

<details open><summary><h2>The GpuProvider (capture) :</h2></summary><blockquote>

The capture reads the framebuffer through a `immcp::GpuProvider` of the app, chosen at compile time :

- `CUSTOM_IMMCP_GPU_PROVIDER_INCLUDE` on the `immcp` target gives the file defining it
- this file defines `IMMCP_GPU_PROVIDER_OVERRIDE`, the name of the class

```cpp
class GpuProvider {
public:
    virtual ~GpuProvider() = default;
    // the pixels of aArea : rgba8, rows from top to bottom, width * height * 4 bytes ; false when they cannot be read
    virtual bool readFramebuffer(const FramebufferArea& aArea, std::vector<uint8_t>& aoRgba) = 0;
};
```

It is called from `endFrame`, after the render of the main window and before its swap. The OpenGL one of the demo :

```cpp
class OpenGLMcpGpuProvider : public immcp::GpuProvider {
public:
    bool readFramebuffer(const immcp::FramebufferArea& aArea, std::vector<uint8_t>& aoRgba) override {
        if ((aArea.width <= 0) || (aArea.height <= 0)) {
            return false;
        }
        // opengl rows go from the bottom : the area is read from its bottom, then its rows are flipped
        std::vector<uint8_t> pixels(static_cast<size_t>(aArea.width) * static_cast<size_t>(aArea.height) * 4U);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadBuffer(GL_BACK);
        glReadPixels(aArea.x, aArea.framebufferHeight - (aArea.y + aArea.height), aArea.width, aArea.height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
        const size_t rowSize = static_cast<size_t>(aArea.width) * 4U;
        aoRgba.resize(pixels.size());
        for (int32_t row = 0; row < aArea.height; ++row) {
            std::memcpy(&aoRgba[static_cast<size_t>(row) * rowSize], &pixels[static_cast<size_t>(aArea.height - 1 - row) * rowSize], rowSize);
        }
        return true;
    }
};

#define IMMCP_GPU_PROVIDER_OVERRIDE OpenGLMcpGpuProvider
```

</blockquote></details>

<details open><summary><h2>The logs :</h2></summary><blockquote>

- `addLog(text)` gives a message, from any thread
- `immcp::CoutCapture` gives `std::cout` and `std::cerr` : each line still goes to the console, and to `addLog`
  (the `std::cerr` lines with a `[cerr] ` prefix)

```cpp
immcp::CoutCapture coutCapture;
coutCapture.start(server);   // from there, the std::cout / std::cerr lines reach the logs tool
...
coutCapture.stop();          // before the server goes away : the streams get their buffers back
```

An app with its own logger calls `addLog` from it instead.

</blockquote></details>

<details open><summary><h2>The tools of the app :</h2></summary><blockquote>

`addTool` takes a `ez::mcp::Tool` : a name, a description, the JSON schema of its arguments and a functor. The functor
runs in `beginFrame`, on the app thread : it can read and change the state of the app.

```cpp
ez::mcp::Tool stateTool;
stateTool.name        = "app_state";
stateTool.description = "The state of the app : the opened document and its modified flag.";
ez::mcp::JsonError jsonError;
ez::mcp::JsonValue::parse("{\"type\":\"object\",\"properties\":{}}", stateTool.inputSchema, jsonError);
stateTool.functor = [&app](const ez::mcp::JsonValue& aArguments, ez::mcp::ToolResult& aoResult) {
    if (!app.hasDocument()) {
        aoResult.addText("no document");
        aoResult.setError(true);
        return;
    }
    aoResult.addText(app.getDocumentName() + (app.isModified() ? " (modified)" : ""));
};
server.addTool(stateTool);
```

`ToolResult` : `addText(text)`, `addImagePng(pngBytes)`, `setError(true)`.

</blockquote></details>

<details open><summary><h2>The demo :</h2></summary><blockquote>

The [demo branch](https://github.com/aiekick/ImMcp/tree/demo) has a minimal glfw + opengl3 app with a few widgets to drive,
and the tests of ImMcp (ctest) :

```bash
ImMcpDemo --mcp 7811 --mcp-token <a token of 32 visible characters at least>
```

</blockquote></details>
