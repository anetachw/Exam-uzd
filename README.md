## Tekstų analizės programa 

Programa, skirta teksto failo analizei naudojant asociatyvius konteinerius (`std::map`, `std::set`) ir `std::string` apdorojimą.
* text1.txt - universalus teksto failas.
* text2.txt - failas su URL adresais.

### Funkcionalumas

1. **Pasikartojančių žodžių skaičiavimas (> 1)** – išvalo skyrybos ženklus, suvienodina raidžių registrą, suskaičiuoja žodžių dažnius ir išveda lentelę į pasirinktą išvesties failą.
2. **Cross-reference lentelė** – kiekvienam daugiau nei vieną kartą pasikartojusiam žodžiui nurodo eilučių numerius, kuriose jis buvo paminėtas.
3. **URL adresų paieška** – iš teksto išrenka pilnus (`http://`, `https://`, `www.`) ir sutrumpintus URL (pvz., `vu.lt`, `saitas.xyz`), atmesdama el. paštus, versijų žymas (pvz., `v1.2`) bei prilipusius skyrybos ženklus gale, ir išveda rezultatus.

### Naudojimo eiga

- Įveskite analizuojamo teksto failo pavadinimą.
-  Meniu pasirinkite veiksmą:
    * **1** - Suskaičiuoti pasikartojančius žodžius;
    * **2** - Generuoti cross-reference lentelę;
    * **3** - Rasti URL adresus;
    * **0** – Baigti darbą. 
- Įveskite išvesties failo pavadinimą (arba paspauskite Enter, kad būtų naudojamas rezultatai.txt).
