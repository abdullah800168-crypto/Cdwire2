#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <cstring>
#include <string>
#include <GLES2/gl2.h>

extern bool g_aimbot, g_espBox, g_espLine, g_espHealth, g_espName;
extern bool g_speed, g_noRecoil, g_instantReload, g_radar, g_resetQuest;
extern float g_speedMult, g_aimFov, g_aimSmooth;
extern int g_aimBone;
extern unsigned int g_espColor;

static char g_keyInput[64] = "";
static bool g_authenticated = false;
static int  g_attempts = 0;
static std::string g_status = "enter key to inject";

void InitImGuiGL(EGLDisplay dpy, EGLSurface surf) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    ImGui::StyleColorsDark();
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 8.f; s.FrameRounding = 5.f;
    s.WindowBorderSize = 1.5f; s.FrameBorderSize = 1.f;
    s.WindowPadding = ImVec2(14, 12);
    auto& c = s.Colors;
    c[ImGuiCol_WindowBg]       = ImVec4(0.045f, 0.03f, 0.08f, 0.94f);
    c[ImGuiCol_Border]         = ImVec4(0.35f, 0.15f, 0.6f, 1.f);
    c[ImGuiCol_TitleBg]        = ImVec4(0.09f, 0.05f, 0.15f, 1.f);
    c[ImGuiCol_TitleBgActive]  = ImVec4(0.22f, 0.09f, 0.38f, 1.f);
    c[ImGuiCol_Button]         = ImVec4(0.28f, 0.11f, 0.48f, 1.f);
    c[ImGuiCol_ButtonHovered]  = ImVec4(0.42f, 0.16f, 0.7f, 1.f);
    c[ImGuiCol_CheckMark]      = ImVec4(0.72f, 0.42f, 1.f, 1.f);
    c[ImGuiCol_Text]           = ImVec4(0.9f, 0.86f, 1.f, 1.f);
    ImGui_ImplOpenGL3_Init("#version 100");
}

bool RenderKeyGate() {
    if (g_authenticated) return true;
    ImGui::SetNextWindowSize(ImVec2(360, 220), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x * 0.5f - 180, ImGui::GetIO().DisplaySize.y * 0.5f - 110), ImGuiCond_Always);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.05f, 0.03f, 0.09f, 0.97f));
    ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.55f, 0.25f, 0.85f, 1.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.f);
    ImGui::Begin("##keygate", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    ImGui::SetCursorPosX((360 - ImGui::CalcTextSize("CD WIRE").x) * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.65f, 0.35f, 1.f, 1.f));
    ImGui::Text("CD WIRE");
    ImGui::PopStyleColor();
    ImGui::SetCursorPosX((360 - ImGui::CalcTextSize("key to inject").x) * 0.5f);
    ImGui::TextDisabled("key to inject");
    ImGui::Separator();
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.09f, 0.05f, 0.15f, 1.f));
    ImGui::SetNextItemWidth(320);
    bool enter = ImGui::InputTextWithHint("##key", "CDVIPV1", g_keyInput, sizeof(g_keyInput), ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_Password);
    ImGui::PopStyleColor();
    ImGui::Spacing();
    ImGui::SetCursorPosX(90);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.35f, 0.12f, 0.55f, 1.f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.5f, 0.18f, 0.75f, 1.f));
    if (ImGui::Button("INJECT", ImVec2(180, 34)) || enter) {
        if (std::strcmp(g_keyInput, "CDVIPV1") == 0) g_authenticated = true;
        else { g_attempts++; g_status = (g_attempts >= 3) ? "locked" : "invalid key"; }
    }
    ImGui::PopStyleColor(2);
    ImGui::Spacing();
    ImGui::SetCursorPosX((360 - ImGui::CalcTextSize(g_status.c_str()).x) * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 0.25f, 0.35f, 1.f));
    ImGui::TextUnformatted(g_status.c_str());
    ImGui::PopStyleColor();
    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
    return g_authenticated;
}

void RenderMenu(bool* open) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();
    if (RenderKeyGate() && *open) {
        ImGui::SetNextWindowSize(ImVec2(430, 520), ImGuiCond_FirstUseEver);
        ImGui::Begin("CD WIRE  v1.0", open);
        if (ImGui::BeginTabBar("##tabs")) {
            if (ImGui::BeginTabItem("Aimbot")) {
                ImGui::Checkbox("Enable Aimbot", &g_aimbot);
                if (g_aimbot) {
                    ImGui::SliderFloat("FOV", &g_aimFov, 20.f, 400.f, "%.0f px");
                    ImGui::SliderFloat("Smooth", &g_aimSmooth, 0.05f, 0.5f, "%.2f");
                }
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Visuals")) {
                ImGui::Checkbox("ESP Box", &g_espBox);
                ImGui::Checkbox("ESP Line", &g_espLine);
                ImGui::Checkbox("ESP Health", &g_espHealth);
                ImGui::Checkbox("ESP Name", &g_espName);
                ImGui::Checkbox("Radar", &g_radar);
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Misc")) {
                ImGui::Checkbox("No Recoil", &g_noRecoil);
                ImGui::Checkbox("Instant Reload", &g_instantReload);
                ImGui::Checkbox("Speed Hack", &g_speed);
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
        ImGui::End();
    }
    ImGui::Render();
    ImGui::ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
