# ImMcp

[![Build](https://github.com/aiekick/ImMcp/actions/workflows/build.yml/badge.svg)](https://github.com/aiekick/ImMcp/actions/workflows/build.yml)

## Purpose

ImMcp is an [MCP](https://modelcontextprotocol.io) server (Model Context Protocol) that lives inside a
[Dear ImGui](https://github.com/ocornut/imgui) application : an MCP client (an AI assistant, a test script) sees the
app and drives it, frame by frame, like a user would.

![immcp_demo](https://github.com/aiekick/ImMcp/blob/demo/doc/immcp_demo.png)

## Features

The server gives these tools to the client :

| Tool | What it does |
|---|---|
| `ui_tree` | the widgets of the last frame : id, visible label, window, rect, visible / hovered / active |
| `capture` | a PNG of the main window, or of a part of it |
| `logs` | the last messages of the app (its `std::cout` / `std::cerr` with `CoutCapture`, or `addLog`) |
| `click`, `move`, `drag`, `wheel` | the mouse, on a point, a widget id or a widget label |
| `key`, `text` | the keyboard : a key with its modifiers, an utf-8 text |

and the app adds its own tools with `addTool`.

- no ui : the app calls a few methods, the server has no window of its own
- listens on 127.0.0.1 only, always asks a bearer token (at least 32 characters, or a fresh one with `"auto"`)
- the calls of the client run on the app thread, at the start of a frame : a tool can read and touch the ui safely
- the inputs are played one step per frame (a click is a press in a frame and a release in the next one)
- C++11, one dependency besides Dear ImGui : `contrib/ezMcp.hpp`, the amalgamated MCP server of
  [ezlibs](https://github.com/aiekick/ezlibs) (MIT)

## ImGui Supported Version

ImMcp follows the master and docking branches of Dear ImGui. The widgets are read through the hooks of
`IMGUI_ENABLE_TEST_ENGINE`, implemented by ImMcp itself (the imgui test engine is not needed).

## Structure

* The library is in the [master branch](https://github.com/aiekick/ImMcp/tree/master)
* A demo app and the tests are in the [demo branch](https://github.com/aiekick/ImMcp/tree/demo)

## Documentation

> [!NOTE]
> for a complete explanation of the api and of each tool, you can check the
> [**Documentation**](https://github.com/aiekick/ImMcp/blob/master/Documentation.md)

## Quick start

CMake : your project gives a target named `imgui`, ImMcp builds it with `IMGUI_ENABLE_TEST_ENGINE`.

```cmake
add_subdirectory(3rdparty/ImMcp)
# optional, for the capture tool : the file of your GpuProvider (see the Documentation)
target_compile_definitions(immcp PRIVATE -DCUSTOM_IMMCP_GPU_PROVIDER_INCLUDE="${CMAKE_CURRENT_SOURCE_DIR}/src/MyGpuProvider.hpp")
target_link_libraries(myApp PRIVATE immcp)
```

In the app :

```cpp
#include <immcp.h>
#include <immcp_cout_capture.h>

immcp::Server server;
server.init("myApp");                    // after ImGui::CreateContext
immcp::CoutCapture coutCapture;          // optional : std::cout / std::cerr reach the logs tool
coutCapture.start(server);
if (!server.start(7811, "auto")) {       // "auto" : a fresh token, read it with getToken()
    std::cout << server.getLastError() << std::endl;
}

while (running) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    server.beginFrame();                 // the calls of the client run here, after the backend inputs
    ImGui::NewFrame();
    // ... the ui of the app ...
    ImGui::Render();
    // ... render the main window ...
    server.endFrame(framebufferWidth, framebufferHeight);  // before the swap : the captures read the frame
    glfwSwapBuffers(window);
}

coutCapture.stop();
server.unit();                           // before ImGui::DestroyContext
```

The client then connects to `http://127.0.0.1:7811/mcp` with the header `Authorization: Bearer <token>`.

## License

ImMcp is under the [MIT License](LICENSE).
