#include <print>
#include <coroutine>

struct Suspend {
    constexpr bool await_ready() const noexcept { return false; }
    constexpr void await_suspend(std::coroutine_handle<>) const noexcept {}
    constexpr void await_resume() const noexcept {}
};

struct [[nodiscard]] TaskCoroutine {
    struct promise_type;
    using handle_type = std::coroutine_handle<promise_type>;
  private:
    handle_type handle;
  public:
    TaskCoroutine(handle_type h) : handle{h} {}
    ~TaskCoroutine() { if (handle) handle.destroy(); }

    bool has_more() const {
        if (not handle || handle.done()) return false;
        handle.resume();
        return not handle.done();
    }

    TaskCoroutine(TaskCoroutine const&) = delete;
    TaskCoroutine(TaskCoroutine &&) noexcept = delete;
    auto operator=(TaskCoroutine const&) -> TaskCoroutine& = delete;
    auto operator=(TaskCoroutine &&) noexcept -> TaskCoroutine& = delete;
};

struct TaskCoroutine::promise_type {
    auto get_return_object() {
        std::println("      [promise] get_return_object");
        return TaskCoroutine{ handle_type::from_promise(*this) };
    }
    auto initial_suspend() noexcept {
        std::println("      [promise] initial_suspend");
        return Suspend{};
    }
    auto final_suspend() noexcept {
        std::println("      [promise] final_suspend");
        return Suspend{};
    }
    void return_void() {
        std::println("      [promise] return_void");
    }
    void unhandled_exception() { std::terminate(); }
};

auto SimpleTask(unsigned n) -> TaskCoroutine {
    std::println("      [coro] start");
    for (auto k = 1U; k <= n; ++k) {
        std::println("      [coro] {} / {} suspend", k, n);
        co_await Suspend{};
        std::println("      [coro] resumed");
    }
    std::println("      [coro] done");
}

int main() {
    std::println("[main] enter");
    auto t = SimpleTask(3);
    std::println("[main] task created");
    for (auto j = 1U; t.has_more(); ++j) {
        std::println("[main] loop {}", j);
    }
    std::println("[main] exit");
}
