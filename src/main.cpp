#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

#include "Visualizer.h"
#include "Renderer.h"
#include "algorithms/BubbleSort.h"
#include "algorithms/SelectionSort.h"
#include "algorithms/InsertionSort.h"
#include "algorithms/MergeSort.h"

// ─────────────────────────────────────────────────────────────────────────────
// buildAlgoNameList — ImGui::Combo needs a const char* array
// ─────────────────────────────────────────────────────────────────────────────
std::vector<const char*> buildNameList(const Visualizer& viz)
{
    std::vector<const char*> names;
    for (auto& a : viz.algorithms)
    {
        names.push_back(a->name().c_str());
    }
        
    return names;
}

// ─────────────────────────────────────────────────────────────────────────────
// drawControlPanel — everything in the left ImGui panel
// ─────────────────────────────────────────────────────────────────────────────
void drawControlPanel(Visualizer& viz) {
    ImGuiIO& io = ImGui::GetIO();

    // Pin panel to left edge, full height
    ImGui::SetNextWindowPos({0, 0});
    ImGui::SetNextWindowSize({300, io.DisplaySize.y});
    ImGui::Begin("##controls",
                 nullptr,
                 ImGuiWindowFlags_NoTitleBar |
                 ImGuiWindowFlags_NoResize   |
                 ImGuiWindowFlags_NoMove     |
                 ImGuiWindowFlags_NoBringToFrontOnFocus);

    // ── Title ────────────────────────────────────────────────────────────────
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
    ImGui::PushFont(nullptr);
    ImGui::TextColored({0.93f, 0.78f, 0.46f, 1.f}, "ALGO VISUALIZER");
    ImGui::PopFont();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Algorithm picker ─────────────────────────────────────────────────────
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "ALGORITHM");
    auto names = buildNameList(viz);
    if (ImGui::Combo("##algo", &viz.selectedAlgo,
                     names.data(), static_cast<int>(names.size()))) {
        viz.reset();
    }
    ImGui::Spacing();

    // ── Info box ─────────────────────────────────────────────────────────────
    if (const Algorithm* a = viz.currentAlgorithm()) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, {0.12f, 0.12f, 0.18f, 1.f});
        ImGui::BeginChild("##info", {0, 90}, true);
        ImGui::TextWrapped("%s", a->description().c_str());
        ImGui::Spacing();
        ImGui::TextColored({0.6f,0.9f,0.7f,1.f},
                           "Time:  %s", a->timeComplexity().c_str());
        ImGui::TextColored({0.6f,0.7f,0.9f,1.f},
                           "Space: %s", a->spaceComplexity().c_str());
        ImGui::EndChild();
        ImGui::PopStyleColor();
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Array size ───────────────────────────────────────────────────────────
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "ARRAY");
    int sz = viz.arraySize;
    if (ImGui::SliderInt("Size", &sz, 5, 100)) {
        viz.arraySize = sz;
        viz.reset();
    }
    if (ImGui::Button("Shuffle", {-1, 0})) viz.reset();

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Playback ─────────────────────────────────────────────────────────────
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "PLAYBACK");
    ImGui::SliderFloat("Speed", &viz.speed, 1.f, 120.f, "%.0f steps/s");
    ImGui::Spacing();

    // [|<]  [<]  [Play/Pause]  [>]  [>|]
    float btnW = (ImGui::GetContentRegionAvail().x - 4 * 6) / 5;

    if (ImGui::Button("|<", {btnW, 32})) { viz.steps.clear(); viz.stepIdx = 0; viz.playing = false; }
    ImGui::SameLine();
    if (ImGui::Button("<",  {btnW, 32})) { viz.pause(); viz.stepBackward(); }
    ImGui::SameLine();

    const char* playLabel = viz.playing ? "||" : " >";
    if (ImGui::Button(playLabel, {btnW, 32})) {
        if (viz.playing) viz.pause();
        else             viz.startPlaying();
    }
    ImGui::SameLine();
    if (ImGui::Button(">",  {btnW, 32})) { viz.pause(); viz.stepForward(); }
    ImGui::SameLine();
    if (ImGui::Button(">|", {btnW, 32})) {
        if (viz.steps.empty()) viz.generateSteps();
        viz.stepIdx = viz.totalSteps() - 1;
        viz.playing = false;
    }

    ImGui::Spacing();

    // Progress bar
    if (!viz.steps.empty()) {
        float progress = static_cast<float>(viz.currentStepNo()) /
                         static_cast<float>(viz.totalSteps() - 1);
        ImGui::ProgressBar(progress, {-1, 6});
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Stats ─────────────────────────────────────────────────────────────────
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "STATS");

    const Step* s = viz.currentStep();
    ImGui::Text("Step        : %d / %d",
                viz.currentStepNo(), viz.totalSteps());
    ImGui::Text("Comparisons : %d", s ? s->comparisons : 0);
    ImGui::Text("Swaps       : %d", s ? s->swaps       : 0);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // ── Message ───────────────────────────────────────────────────────────────
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "LOG");
    ImGui::PushStyleColor(ImGuiCol_ChildBg, {0.10f, 0.10f, 0.16f, 1.f});
    ImGui::BeginChild("##log", {0, 60}, true);
    if (s) ImGui::TextWrapped("%s", s->message.c_str());
    else   ImGui::TextColored({0.5f,0.5f,0.5f,1.f}, "Press Play to start.");
    ImGui::EndChild();
    ImGui::PopStyleColor();

    // ── Legend ────────────────────────────────────────────────────────────────
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    ImGui::TextColored({0.6f, 0.6f, 0.8f, 1.f}, "LEGEND");

    auto dot = [](float r, float g, float b) {
        ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddRectFilled(
            {p.x, p.y + 3}, {p.x + 12, p.y + 15},
            IM_COL32(int(r*255), int(g*255), int(b*255), 255), 2.f);
        ImGui::Dummy({16, 16});
    };

    dot(0.39f, 0.39f, 0.47f); ImGui::SameLine(); ImGui::Text("Unsorted");
    dot(0.98f, 0.78f, 0.46f); ImGui::SameLine(); ImGui::Text("Comparing");
    dot(0.94f, 0.60f, 0.48f); ImGui::SameLine(); ImGui::Text("Swapping");
    dot(0.36f, 0.79f, 0.65f); ImGui::SameLine(); ImGui::Text("Sorted");
    dot(0.69f, 0.66f, 0.93f); ImGui::SameLine(); ImGui::Text("Pivot / Min");

    ImGui::End();
}

// ─────────────────────────────────────────────────────────────────────────────
// main
// ─────────────────────────────────────────────────────────────────────────────
int main() {
    // ── Window ───────────────────────────────────────────────────────────────
    sf::RenderWindow window(sf::VideoMode({1280, 720}),
                            "Algo Visualizer",
                            sf::Style::Default);
    window.setFramerateLimit(60);

    // ── ImGui-SFML init ──────────────────────────────────────────────────────
    ImGui::SFML::Init(window);

    // Dark theme
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding    = 0.f;
    style.FrameRounding     = 4.f;
    style.ScrollbarRounding = 4.f;
    style.WindowBorderSize  = 0.f;

    // ── Visualizer setup ─────────────────────────────────────────────────────
    Visualizer viz;
    viz.algorithms.push_back(std::make_unique<BubbleSort>());
    viz.algorithms.push_back(std::make_unique<SelectionSort>());
    viz.algorithms.push_back(std::make_unique<InsertionSort>());
    viz.algorithms.push_back(std::make_unique<MergeSort>());
    viz.init();

    Renderer renderer;
    sf::Clock clock;

    // ── Main loop ────────────────────────────────────────────────────────────
    while (window.isOpen()) 
    {
        while (const std::optional<sf::Event> event = window.pollEvent()) 
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>()) window.close();

            // Keyboard shortcuts  (SFML 3.x event API)
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                switch (key->code) {
                    case sf::Keyboard::Key::Space:
                        if (viz.playing) viz.pause();
                        else             viz.startPlaying();
                        break;
                    case sf::Keyboard::Key::Right: viz.pause(); viz.stepForward();  break;
                    case sf::Keyboard::Key::Left:  viz.pause(); viz.stepBackward(); break;
                    case sf::Keyboard::Key::R:     viz.reset(); break;
                    default: break;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        ImGui::SFML::Update(window, sf::seconds(dt));

        viz.update(dt);

        // Build ImGui UI
        drawControlPanel(viz);

        // Draw SFML canvas
        renderer.draw(window, viz);

        // Render ImGui on top
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
