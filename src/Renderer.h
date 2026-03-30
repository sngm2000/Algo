#pragma once
#include <SFML/Graphics.hpp>
#include "Visualizer.h"

// ─────────────────────────────────────────────────────────────────────────────
// Renderer
//
// Reads from Visualizer and draws everything onto the SFML window.
// Knows nothing about ImGui — ImGui draws itself on top separately.
// ─────────────────────────────────────────────────────────────────────────────

class Renderer {
public:
    // ── Colours ───────────────────────────────────────────────────────────────
    inline static const sf::Color COL_BG      {18,  18,  24};
    inline static const sf::Color COL_DEFAULT {100, 100, 120};
    inline static const sf::Color COL_COMPARE {250, 199, 117};
    inline static const sf::Color COL_SWAP    {240, 153, 123};
    inline static const sf::Color COL_SORTED  {93,  202, 165};
    inline static const sf::Color COL_PIVOT   {175, 169, 236};

    void draw(sf::RenderWindow& window, const Visualizer& viz) {
        window.clear(COL_BG);

        // Leave left panel (300px) for ImGui; draw bars in the remaining space
        const float panelW  = 300.f;
        const float padding = 16.f;
        const float canvasX = panelW + padding;
        const float canvasW = window.getSize().x - canvasX - padding;
        const float canvasH = window.getSize().y - padding * 2;
        const float canvasY = padding;

        const Step* step = viz.currentStep();
        if (!step) {
            // No steps yet — draw the raw shuffled array in default colour
            drawBars(window, viz.rawArray(), {}, -1, -1, -1, -1, -1,
                     canvasX, canvasY, canvasW, canvasH);
        } else {
            drawBars(window, step->array, step->sorted,
                     step->compareA, step->compareB,
                     step->swapA,    step->swapB,
                     step->pivot,
                     canvasX, canvasY, canvasW, canvasH);
        }
    }

private:
    void drawBars(sf::RenderWindow& window,
                  const std::vector<int>& arr,
                  const std::set<int>&    sorted,
                  int ca, int cb, int sa, int sb, int piv,
                  float x, float y, float w, float h)
    {
        if (arr.empty()) return;

        int   n       = static_cast<int>(arr.size());
        int   maxVal  = *std::max_element(arr.begin(), arr.end());
        float barW    = (w - (n - 1) * 2.f) / n;   // 2px gap between bars

        for (int i = 0; i < n; i++) {
            float barH = (static_cast<float>(arr[i]) / maxVal) * h;
            float bx   = x + i * (barW + 2.f);
            float by   = y + h - barH;

            sf::Color col = COL_DEFAULT;
            if      (i == sa || i == sb)          col = COL_SWAP;
            else if (i == ca || i == cb)          col = COL_COMPARE;
            else if (i == piv)                    col = COL_PIVOT;
            else if (sorted.count(i))             col = COL_SORTED;

            sf::RectangleShape bar(sf::Vector2f{barW, barH});
            bar.setPosition(sf::Vector2f{bx, by});
            bar.setFillColor(col);
            window.draw(bar);
        }
    }
};
