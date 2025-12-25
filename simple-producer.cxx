#include <print>
#include <coroutine>

struct [[nodiscard]] ProducerCoroutine {
    struct promise_type {
        auto get_return_object() {
            return ProducerCoroutine{ handle_type::from_promise(*this) };
        }
         auto initial_suspend() noexcept { return std::suspend_always{}; }
         auto final_suspend()   noexcept { return std::suspend_always{}; }
         void unhandled_exception() {}

        unsigned returned_value = 0;
        void return_value(unsigned value) { returned_value = value; }
    };
    using handle_type = std::coroutine_handle<promise_type>;
  private:
    handle_type handle;
  public:
    ProducerCoroutine(handle_type h) : handle{h} {}
    ~ProducerCoroutine() { if (handle) handle.destroy(); }

    bool has_more() const {
        if (not handle || handle.done()) return false;
        handle.resume();
        return not handle.done();
    }
    auto get_result() const {
        return handle.promise().returned_value;
    }

    ProducerCoroutine(ProducerCoroutine const&) = delete;
    auto operator=(ProducerCoroutine const&) -> ProducerCoroutine& = delete;
};

auto Producer(unsigned n) -> ProducerCoroutine {
    std::println("      [coro] start");
    auto sum = 0U;
    for (auto k = 1U; k <= n; ++k) {
        std::println("      [coro] {} / {} suspend", k, n);
        sum += k;
        co_await std::suspend_always{};
        std::println("      [coro] resumed");
    }
    std::println("      [coro] done");
    co_return sum;
}

int main() {
    std::println("[main] enter");
    auto p = Producer(3);
    std::println("[main] producer created");
    for (auto j = 1U; p.has_more(); ++j) {
        std::println("[main] loop {}", j);
    }
    std::println("[main] exit: sum={}", p.get_result());
}
