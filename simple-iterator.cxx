#include <coroutine>
#include <print>
#include <iterator>
#include <utility>

struct [[nodiscard]] IteratorCoroutine {
    struct promise_type {
        auto get_return_object() {
            return IteratorCoroutine{handle_type::from_promise(*this)};
        }
        static auto initial_suspend() noexcept { return std::suspend_always{}; }
        static auto final_suspend()   noexcept { return std::suspend_always{}; }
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
    IteratorCoroutine(handle_type h) : handle{h} {}
    ~IteratorCoroutine() { if (handle) handle.destroy(); }
    IteratorCoroutine(IteratorCoroutine const&) = delete;
    auto operator=(IteratorCoroutine const&) -> IteratorCoroutine& = delete;

    struct Iterator {
        handle_type coroutine;
        Iterator(handle_type h_) : coroutine{h_} {}
        void operator++() { coroutine.resume(); }
        auto operator*() const {
            return coroutine.promise().yielded_value;
        }
        bool operator==(std::default_sentinel_t) const {
            return not coroutine || coroutine.done();
        }
    };

    auto begin() -> Iterator {
        if (handle) handle.resume();
        return Iterator{handle};
    }
    auto end() { return std::default_sentinel_t{}; }
};

auto Iterator(unsigned n) -> IteratorCoroutine {
    std::println("      [coro] start");
    for (auto k = 1U; k <= n; ++k) {
        std::println("      [coro] {} / {} suspend", k, n);
        co_yield k;
        std::println("      [coro] resumed");
    }
    std::println("      [coro] done");
}

void usecase_while() {
    std::println("-- while-loop --");
    auto coro = Iterator(3);
    auto iter = coro.begin();
    std::println("[main] iterator created");
    while (iter != coro.end()) {
        auto value = *iter;
        std::println("[main] value={}", value);
        ++iter;
    }
}

void usecase_foreach() {
    std::println("-- foreach-loop --");
    for (auto k: Iterator(3)) std::println("[main] value={}", k);
}

void usecase_fibonacci() {
    std::println("-- fibonacci --");
    auto fib = [](unsigned N) -> IteratorCoroutine {
        std::println("      [coro] start");
        auto f1 = 1U;
        auto f2 = 1U;
        for (auto k = 1U; k <= N; ++k) {
            std::println("      [coro] emit {}", f1);
            co_yield f1;
            f1 = std::exchange(f2, f1+f2);
        }
        std::println("      [coro] done");
    };
    for (auto k : fib(10)) std::println("[main] {}", k);
}

int main() {
    std::println("[main] enter");
    usecase_while();
    usecase_foreach();
    usecase_fibonacci();
    std::println("[main] exit");
}
