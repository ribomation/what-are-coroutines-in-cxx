#include <print>
#include <coroutine>

struct [[nodiscard]] GeneratorCoroutine {
    struct promise_type {
        auto get_return_object() {
            return GeneratorCoroutine{ handle_type::from_promise(*this) };
        }
        static auto initial_suspend() noexcept { return std::suspend_always{}; }
        static auto final_suspend() noexcept { return std::suspend_always{}; }
        static void unhandled_exception() {}
        static void return_void() {}

        unsigned yielded_value = 0;
        auto yield_value(unsigned value) {
            yielded_value = value;
            return std::suspend_always{};
        }
    };
    using handle_type = std::coroutine_handle<promise_type>;
  private:
    handle_type handle;
  public:
    GeneratorCoroutine(handle_type h) : handle{h} {}
    ~GeneratorCoroutine() { if (handle) handle.destroy(); }

    bool has_more() const {
        if (not handle || handle.done()) return false;
        handle.resume();
        return not handle.done();
    }
    auto get_current_value() const {
        return handle.promise().yielded_value;
    }

    GeneratorCoroutine(GeneratorCoroutine const&) = delete;
    auto operator=(GeneratorCoroutine const&) -> GeneratorCoroutine& = delete;
};

auto Generator(unsigned n) -> GeneratorCoroutine {
    std::println("      [coro] start");
    for (auto k = 1U; k <= n; ++k) {
        std::println("      [coro] {} / {} suspend", k, n);
        co_yield k;
        std::println("      [coro] resumed");
    }
    std::println("      [coro] done");
}

int main() {
    std::println("[main] enter");
    auto g = Generator(3);
    std::println("[main] generator created");
    while (g.has_more()) {
        std::println("[main] loop value={}", g.get_current_value());
    }
    std::println("[main] exit");
}
