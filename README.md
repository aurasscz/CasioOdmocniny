# Mocniny – doplněk pro Casio fx-9860GIII

Zadáš celé číslo a doplněk vypíše, jakou mocninou je:

```
16
= 2^4
= 4^2
```

Najde **všechny** zápisy `a^k` (k ≥ 2), např. `65536 = 2^16 = 4^8 = 16^4 = 256^2`.
Umí i záporná čísla (`-8 = (-2)^3`) a čísla až do 18 číslic.

## Instalace do kalkulačky

1. Stáhni soubor **`Mocniny.g1a`** z tohoto repozitáře.
2. Připoj kalkulačku USB kabelem k počítači. Na kalkulačce se objeví volba
   připojení – zvol **USB Flash** (tlačítko F1).
3. Kalkulačka se v počítači ukáže jako disk. Zkopíruj `Mocniny.g1a` do jeho
   kořenové složky.
4. Kalkulačku bezpečně odpoj (vysunout disk). Po odpojení si soubory
   zaindexuje a v hlavním menu (MENU) přibude ikona **Mocniny**.

## Ovládání

| Klávesa | Funkce |
|---|---|
| `0`–`9` | psaní čísla |
| `(-)` nebo `−` | přepnutí znaménka |
| `DEL` | smaže poslední číslici |
| `AC/ON` | smaže celé číslo |
| `EXE` | spočítá |
| `▲` / `▼` | posun ve výsledcích, když se nevejdou |
| `EXIT` | konec, `MENU` = hlavní menu |

## Sestavení ze zdrojáků

Potřebuješ [fxSDK](https://git.planet-casio.com/Lephenixnoir/fxsdk)
s knihovnou [gint](https://git.planet-casio.com/Lephenixnoir/gint)
(nejsnáz přes GiteaPC). Pak v kořeni repozitáře:

```
fxsdk build-fx
```

Výsledek je `Mocniny.g1a`. Výpočetní logika je v `src/powers.h`
(čisté C, dá se otestovat i na PC), rozhraní v `src/main.c`.
