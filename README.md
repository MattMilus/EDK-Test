# Przykładowa aplikacja UEFI

Prosty przykład kompilacji i uruchomienia aplikacji UEFI w emulatorze QEMU z użyciem EDK II.

## Instalacja

W systemie Debian/Ubuntu uruchom:

```bash
chmod +x install.sh run.sh
./install.sh
```

`install.sh` to szybki skrypt przygotowujący środowisko: instaluje wymagane narzędzia i pakiety przez `apt`, pobiera EDK II do `~/src/edk2`, inicjalizuje submoduły, kompiluje BaseTools i tworzy katalog `MyApp`. Skrypt wymaga `sudo` do instalacji pakietów.

## Dodanie aplikacji do kompilacji

Po instalacji otwórz plik:

```text
~/src/edk2/OvmfPkg/OvmfPkgX64.dsc
```

W sekcji `[Components]` dodaj:

```text
MyApp/main.inf
```

Ten wpis informuje EDK II, że moduł `MyApp` ma być uwzględniony podczas kompilacji.

## Kompilacja i uruchomienie

Uruchom `run.sh`, podając ścieżkę do pliku źródłowego:

```bash
./run.sh /ścieżka/do/main.c
```

Obok wskazanego pliku `main.c` musi znajdować się `main.inf`. Skrypt kopiuje oba pliki do `~/src/edk2/MyApp`, konfiguruje środowisko EDK II, kompiluje obraz OVMF i uruchamia aplikację w QEMU. 

## Pliki przykładu

- `main.c` - przykładowa aplikacja „Hello Square”; używa protokołu Graphics Output do narysowania zielonego kwadratu 100 × 100 pikseli.
- `main.inf` - opis modułu dla EDK II. Wskazuje plik źródłowy, pakiet, używane biblioteki i protokół.
- `install.sh` - instalacja narzędzi i przygotowanie EDK II.
- `run.sh` - skopiowanie aplikacji, kompilacja i uruchomienie jej w QEMU.
