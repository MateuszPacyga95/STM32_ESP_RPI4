# BME680 — rejestr długu technicznego

Stan: 07.12.2026 | Projekt: STM32 / Embedded C

Cel: zachować otwarte zadania po refaktoryzacji drivera. Nie rozszerzać bieżącego zakresu przed zakończeniem weryfikacji sprzętowej i zaplanowanych testów jednostkowych, chyba że ujawniony błąd blokuje działanie.

## Backlog

| ID | Priorytet | Zadanie | Kryterium zamknięcia | Status |
|---|---|---|---|---|
| TD-01 | Wysoki | Zastąpić HAL_MAX_DELAY w adapterze SPI ograniczonym timeoutem. | Komunikacja ma ograniczony czas oczekiwania; błąd jest propagowany; CS jest zwalniany; aplikacja może obsłużyć błąd. | Otwarte |
| TD-02 | Średni | Zweryfikować zapis rejestru SPI STATUS (0x73), bit spi_mem_page (0x10). | Sprawdzić wymagania dokumentacji dotyczące pozostałych bitów; zastosować Read-Modify-Write, jeśli potrzebne; sprawdzić obie strony. | Otwarte |
| TD-03 | Średni | Zweryfikować opóźnienia HAL_Delay(1U) przy CS. | Porównać wymagania czasowe z przebiegami analizatora logicznego; usunąć zbędne opóźnienia bez pogorszenia komunikacji. | Otwarte |
| TD-04 | Średni | Dokończyć pomiar gazu. | Skonfigurować grzałkę, sprawdzić ważność pomiaru, obliczyć rezystancję gazu i zintegrować dane z loggerem Python. | Otwarte |
| TD-05 | Niski | Obsłużyć wiele instancji czujnika z różnymi pinami CS. | Dane SPI i CS są przekazywane w kontekście adaptera; niezależne instancje nie korzystają z jednego na sztywno wpisanego CS. | Otwarte |
| TD-06 | Niski | Ograniczyć powielanie kodu zwalniającego CS. | Wszystkie ścieżki sukcesu i błędów bezpiecznie zwalniają CS, bez zbędnych powtórzeń. | Otwarte |

## Dodatkowe punkty do weryfikacji

- [ ] Gotowość nowych danych zamiast polegania wyłącznie na HAL_Delay(108U).
- [ ] Spójność odczytów wielobajtowych i zestawu pomiarów; ewentualny odczyt blokowy po świadomej decyzji architektonicznej.
- [ ] Zachowanie SetMode w forced mode (automatyczny powrót do sleep i odczyt zwrotny).
- [ ] Jawne rzutowania len na size_t przy porównaniu i na uint16_t przy transmisji UART, po potwierdzeniu zakresu.
- [ ] Ostrzeżenia kompilatora.
- [ ] Rozważyć rozróżnienie timeoutu od pozostałych błędów komunikacji w BME680_Status; obecnie OK/ERROR.

## Stan bieżącej pracy (nie jest długiem technicznym)

- [x] Firmware uruchomiony w debuggerze; odczyt Chip ID = 0x61 potwierdzony.
- [ ] Potwierdzić zakończenie BME680_Init() z BME680_OK.
- [ ] Potwierdzić konfigurację i poprawność pomiarów UART na STM32.
- [ ] Wykonać zaplanowane testy jednostkowe: poprawny Chip ID, błędny Chip ID, błąd komunikacji, argumenty NULL.

## Zasady utrzymania rejestru

- Aktualizować przy kolejnych planach rozwoju i code review.
- Nie usuwać otwartych pozycji. Po wdrożeniu i weryfikacji zmienić status na Zamknięte i dopisać datę oraz dowód (test, commit, log).
- W pierwszej kolejności realizować pozycje o wysokim priorytecie.
- Sugerowana lokalizacja w repozytorium: `docs/BME680_TECHNICAL_DEBT.md`.
