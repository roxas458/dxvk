#pragma once
#include <chrono>
#include <cstdio>
#include <cstdlib>

namespace dxvk {
  // Fork-only opt-in wall-clock tracing. Logging may perturb timings.
  class PresentDiagnosticScope {
  public:
    explicit PresentDiagnosticScope(const char* label)
    : m_label(label), m_enabled(enabled()) {
      if (m_enabled) m_start = Clock::now();
    }
    ~PresentDiagnosticScope() noexcept {
      if (!m_enabled) return;
      const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
        Clock::now() - m_start).count();
      std::fprintf(stderr, "DXVK_PRESENT_DIAG,%s,%lld\n",
        m_label, static_cast<long long>(us));
    }
    PresentDiagnosticScope(const PresentDiagnosticScope&) = delete;
    PresentDiagnosticScope& operator=(const PresentDiagnosticScope&) = delete;
  private:
    using Clock = std::chrono::steady_clock;
    static bool enabled() {
      static const bool value = [] {
        const char* env = std::getenv("DXVK_PRESENT_DIAG");
        return env && env[0] == '1' && env[1] == '\0';
      }();
      return value;
    }
    const char* m_label;
    bool m_enabled;
    Clock::time_point m_start{};
  };
}
