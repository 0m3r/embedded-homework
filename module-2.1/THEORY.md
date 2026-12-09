# Теорія — C++ для мікроконтролерів

## Ресурсні обмеження

Embedded C++ вимагає передбачуваних memory use і execution time.
Dynamic allocation не заборонена мовою, але fragmented heap,
allocation failure і variable latency часто неприйнятні. Тому
довгоживучі об'єкти, fixed buffers і compile-time configuration
зазвичай кращі.

STL також не є автоматично забороненою: `std::array`, algorithms і
частина type utilities не потребують heap. Рішення приймають за
реальною implementation, binary size і timing, а не за назвою STL.

## Superloop

```cpp
int main() {
    initHardware();
    while (true) {
        readInputs();
        updateState();
        writeOutputs();
    }
}
```

Кожна операція має бути bounded і неблокуючою. State зберігається між
ітераціями.

## `volatile`

`volatile` повідомляє compiler, що object може змінитися поза звичайним
потоком, наприклад ISR або hardware register. Він:

- не робить операцію atomic;
- не забезпечує thread synchronization;
- не створює memory ordering;
- не захищає складену операцію read-modify-write.

Shared state між ISR і main потребує atomic access або critical section.

## `const` і `constexpr`

- `const` забороняє зміну object через цей interface;
- `constexpr` дозволяє compile-time evaluation за виконання вимог;
- розміщення у Flash залежить від target, linker і способу використання.

## Ініціалізація

Порядок: clocks → pin mux → peripheral configuration → clear pending
flags → interrupts → application. Outputs спочатку встановлюють у
безпечний рівень, а вже потім вмикають driver.

## Відео

[![volatile у C/C++](https://img.youtube.com/vi/GeblxEQIPFM/hqdefault.jpg)](https://www.youtube.com/watch?v=GeblxEQIPFM)

## Матеріали

- [C++ in embedded systems](https://medium.com/@ethrynto/c-in-embedded-systems-modern-practices-for-resource-constrained-environments-84627194f855)
- [`const` і `constexpr`](https://aticleworld.com/cpp-const-vs-constexpr-explained/)
