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

Uruchom `run.sh` bez argumentów (wcześniej trzeba było podać kompilowany plik, teraz zakładamy, że w folderze src/ znajduje się main.c):

```bash
./run.sh
```

Skrypt kopiuje wszystkie pliki z katalogu `src/` do `~/src/edk2/MyApp`, konfiguruje środowisko EDK II, kompiluje obraz OVMF i uruchamia aplikację w QEMU. Każdy plik źródłowy, który ma być kompilowany, musi być również wymieniony w sekcji `[Sources]` pliku `src/main.inf`.

## Pliki przykładu

- `src/main.c` - przykładowa aplikacja „Hello Square”; używa protokołu Graphics Output do narysowania zielonego kwadratu 100 × 100 pikseli.
- `src/main.inf` - opis modułu dla EDK II. Wskazuje pliki źródłowe, pakiet, używane biblioteki i protokół.
- `install.sh` - instalacja narzędzi i przygotowanie EDK II.
- `run.sh` - skopiowanie aplikacji, kompilacja i uruchomienie jej w QEMU.
