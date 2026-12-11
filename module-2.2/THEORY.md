# Теорія — керування потужним навантаженням

## Чому GPIO недостатньо

GPIO створює logic signal, але не є power supply. Motor, relay coil і
потужний LED потребують значно більшого current та створюють transients.
Їх підключають через driver stage.

## BJT і MOSFET як ключ

BJT потребує base current і resistor. Для saturation перевіряють
collector current та forced beta. Logic-level N-MOSFET керується
напругою gate; важливий `RDS(on)` саме при `VGS = 3.3 V`, а не лише
threshold voltage.

Типова low-side схема:

```text
+V ── load ── transistor ── GND
                 ↑
               GPIO
```

MCU GND і power-stage GND мають спільний reference, якщо немає
galvanic isolation.

## Inductive load

Після вимкнення coil намагається зберегти current. Flyback diode
створює безпечний шлях:

```text
diode cathode → +V
diode anode   → transistor/load low side
```

Для швидкого release реле можуть застосовувати TVS або diode+Zener,
розраховані під driver.

## Decoupling

Bulk capacitor допомагає при повільніших current surges, ceramic
capacitor — при high-frequency noise. Ємність не виправляє слабкий
power supply, тонкі wires або неправильне grounding.

## Відео

[![Транзисторний ключ](https://img.youtube.com/vi/LkerXyGtKfs/hqdefault.jpg)](https://www.youtube.com/watch?v=LkerXyGtKfs)

[![Flyback diode](https://img.youtube.com/vi/-I7G45-XZg0/hqdefault.jpg)](https://www.youtube.com/watch?v=-I7G45-XZg0)

[![Керування навантаженням](https://img.youtube.com/vi/kAupN59Ia9w/hqdefault.jpg)](https://www.youtube.com/watch?v=kAupN59Ia9w)

[![Напруга, ЕРС і джерело живлення](https://img.youtube.com/vi/qzeU6bs6BPc/hqdefault.jpg)](https://www.youtube.com/watch?v=qzeU6bs6BPc)
