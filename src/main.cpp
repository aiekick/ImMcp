// the demo of ImMcp : a minimal glfw + opengl3 dear imgui app, with a few widgets to drive, and its MCP server
//   ImMcpDemo --mcp <port> [--mcp-token <token|auto>]
// an MCP client then sees it (capture, ui_tree, logs) and drives it (click, move, drag, wheel, key, text)

#include <glad/glad.h>  // before glfw : the opengl functions of the demo
#include <GLFW/glfw3.h>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <immcp.h>
#include <immcp_cout_capture.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

// the options of the command line
struct DemoOptions {
    int32_t mcpPort{};           // 0 : no MCP server
    std::string mcpToken{"auto"};
};

bool readOptions(int32_t aArgc, char** aArgv, DemoOptions& aoOptions) {
    for (int32_t argIdx = 1; argIdx < aArgc; ++argIdx) {
        const std::string arg = aArgv[argIdx];
        const bool hasValue   = ((argIdx + 1) < aArgc);
        if ((arg == "--mcp") && hasValue) {
            aoOptions.mcpPort = std::atoi(aArgv[++argIdx]);
            if ((aoOptions.mcpPort <= 0) || (aoOptions.mcpPort > 65535)) {
                std::cout << "the MCP port must be in [1, 65535]" << std::endl;
                return false;
            }
        } else if ((arg == "--mcp-token") && hasValue) {
            aoOptions.mcpToken = aArgv[++argIdx];
        } else {
            std::cout << "usage : ImMcpDemo [--mcp <port>] [--mcp-token <token|auto>]" << std::endl;
            return false;
        }
    }
    return true;
}

// the widgets to drive : a button with its counter, a checkbox, an input text, a slider, a header with a content
struct DemoState {
    int32_t clickCount{};
    bool isEnabled{true};
    char name[128]{"ImMcp"};
    float value{0.5f};
    bool showImGuiDemo{};
};

void drawDemoWindow(DemoState& aoState) {
    ImGui::SetNextWindowPos(ImVec2(40.0f, 40.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(420.0f, 300.0f), ImGuiCond_FirstUseEver);
    if (ImGui::Begin("ImMcp Demo")) {
        if (ImGui::Button("Click me")) {
            ++aoState.clickCount;
            std::cout << "the button was clicked " << aoState.clickCount << " times" << std::endl;  // for the logs tool
        }
        ImGui::SameLine();
        ImGui::Text("clicked %d times", aoState.clickCount);
        ImGui::Checkbox("Enabled", &aoState.isEnabled);
        ImGui::InputText("Name", aoState.name, sizeof(aoState.name));
        ImGui::SliderFloat("Value", &aoState.value, 0.0f, 1.0f);
        if (ImGui::CollapsingHeader("Details")) {
            ImGui::Text("Hello %s, the value is %.2f", aoState.name, aoState.value);
        }
        ImGui::Checkbox("Show the Dear ImGui demo", &aoState.showImGuiDemo);
    }
    ImGui::End();
    if (aoState.showImGuiDemo) {
        ImGui::ShowDemoWindow(&aoState.showImGuiDemo);
    }
}

void glfwErrorCallback(int aError, const char* aDescription) {
    std::cerr << "glfw error " << aError << " : " << aDescription << std::endl;
}

}  // namespace

int main(int argc, char** argv) {
    DemoOptions options;
    if (!readOptions(static_cast<int32_t>(argc), argv, options)) {
        return 1;
    }

    glfwSetErrorCallback(glfwErrorCallback);
    if (!glfwInit()) {
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    GLFWwindow* windowPtr = glfwCreateWindow(1024, 640, "ImMcp Demo", nullptr, nullptr);
    if (windowPtr == nullptr) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(windowPtr);
    glfwSwapInterval(1);
    if (gladLoadGL() == 0) {
        std::cerr << "the opengl functions could not be loaded" << std::endl;
        return 1;
    }

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplGlfw_InitForOpenGL(windowPtr, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // the MCP server : the widgets recorder is installed at init, the server listens only with --mcp
    immcp::Server mcpServer;
    mcpServer.init("ImMcpDemo");
    immcp::CoutCapture coutCapture;  // std::cout / std::cerr reach the logs tool
    coutCapture.start(mcpServer);
    if (options.mcpPort > 0) {
        if (mcpServer.start(static_cast<uint16_t>(options.mcpPort), options.mcpToken)) {
            std::cout << "MCP : listening on 127.0.0.1:" << mcpServer.getPort() << std::endl;
        } else {
            std::cout << "MCP : the server did not start : " << mcpServer.getLastError() << std::endl;
        }
    }

    DemoState state;
    while (!glfwWindowShouldClose(windowPtr)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        mcpServer.beginFrame();  // the calls of the clients run here, their inputs go after the ones of the backend
        ImGui::NewFrame();

        drawDemoWindow(state);

        ImGui::Render();
        int framebufferWidth  = 0;
        int framebufferHeight = 0;
        glfwGetFramebufferSize(windowPtr, &framebufferWidth, &framebufferHeight);
        glViewport(0, 0, framebufferWidth, framebufferHeight);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        mcpServer.endFrame(static_cast<int32_t>(framebufferWidth), static_cast<int32_t>(framebufferHeight));  // before the swap : the captures read it
        glfwSwapBuffers(windowPtr);
    }

    coutCapture.stop();
    mcpServer.unit();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(windowPtr);
    glfwTerminate();
    return 0;
}
