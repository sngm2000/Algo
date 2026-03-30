#pragma once
#include <vector>
#include <memory>
#include <random>
#include <algorithm>
#include <numeric>
#include "Step.h"
#include "algorithms/Algorithm.h"

// ─────────────────────────────────────────────────────────────────────────────
// Visualizer
//
// Owns the current array, the list of recorded steps, and playback state.
// The ImGui UI calls methods on this object; the Renderer reads from it.
// ─────────────────────────────────────────────────────────────────────────────

class Visualizer {
public:
    // ── Playback state ────────────────────────────────────────────────────────
    bool  playing   = false;
    float speed     = 10.0f;   // steps per second
    int   arraySize = 40;

    // ── Algorithm list ────────────────────────────────────────────────────────
    std::vector<std::unique_ptr<Algorithm>> algorithms;
    int selectedAlgo = 0;

    // ── Step data ─────────────────────────────────────────────────────────────
    std::vector<Step> steps;
    int               stepIdx = 0;

    // ── Init ──────────────────────────────────────────────────────────────────
    void init() {
        shuffleArray();
    }

    // ── Array helpers ─────────────────────────────────────────────────────────
    void shuffleArray() {
        playing = false;
        steps.clear();
        stepIdx = 0;

        m_array.resize(arraySize);
        std::iota(m_array.begin(), m_array.end(), 1);
        std::shuffle(m_array.begin(), m_array.end(),
                     std::mt19937{std::random_device{}()});
    }

    // ── Algorithm control ─────────────────────────────────────────────────────
    void generateSteps() {
        if (selectedAlgo < 0 || selectedAlgo >= (int)algorithms.size()) return;
        steps   = algorithms[selectedAlgo]->generateSteps(m_array);
        stepIdx = 0;
        playing = false;
    }

    void startPlaying() {
        if (steps.empty()) generateSteps();
        playing = true;
    }

    void pause()  { playing = false; }
    void reset()  { steps.clear(); stepIdx = 0; playing = false; shuffleArray(); }

    void stepForward() {
        if (stepIdx < (int)steps.size() - 1) stepIdx++;
    }

    void stepBackward() {
        if (stepIdx > 0) stepIdx--;
    }

    // ── Called every frame ────────────────────────────────────────────────────
    void update(float dt) {
        if (!playing || steps.empty()) return;

        m_elapsed += dt;
        float interval = 1.0f / speed;

        while (m_elapsed >= interval) {
            m_elapsed -= interval;
            if (stepIdx < (int)steps.size() - 1) {
                stepIdx++;
            } else {
                playing = false;
                m_elapsed = 0.f;
                break;
            }
        }
    }

    // ── Current snapshot ──────────────────────────────────────────────────────
    const Step* currentStep() const {
        if (steps.empty()) return nullptr;
        return &steps[stepIdx];
    }

    const std::vector<int>& rawArray() const { return m_array; }

    int totalSteps()    const { return static_cast<int>(steps.size()); }
    int currentStepNo() const { return stepIdx; }

    const Algorithm* currentAlgorithm() const {
        if (selectedAlgo >= 0 && selectedAlgo < (int)algorithms.size())
            return algorithms[selectedAlgo].get();
        return nullptr;
    }

private:
    std::vector<int> m_array;
    float            m_elapsed = 0.f;
};
