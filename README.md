# Tetris w konsoli

Konsolowy Tetris napisany w C++17, działa na Linuksie i Windowsie.

## Uruchomienie

**Windows:** pobierz `tetris.exe` z [Releases](https://github.com/Najdz3l/Tetris-Console/releases/latest) i uruchom.

**Linux** (wymaga CMake 3.16+ i kompilatora C++17):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/tetris
```

## Sterowanie

| Klawisz | Działanie |
|---------|-----------|
| A / D   | ruch w lewo / prawo |
| W       | obrót |
| S       | szybsze opadanie |
| Spacja  | natychmiastowe zrzucenie |
| P       | pauza |
| Q       | wyjście |

## Punktacja

| Linie naraz | 1  | 2   | 3   | 4    |
|-------------|----|-----|-----|------|
| Punkty      | 40 | 100 | 300 | 1200 |

Punkty za linie mnoży się przez poziom. Co 10 linii poziom rośnie i klocki spadają szybciej.
Szybsze opadanie daje 1 punkt za pole, zrzucenie 2 punkty za pole.

## Struktura

- `Game`: logika gry
- `Board`: plansza i kolizje
- `Tetromino`: kształty klocków
- `Renderer`: rysowanie
- `Terminal_*`: klawiatura i konsola (osobno Linux i Windows)
