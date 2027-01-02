# Osvětlovací modely a materiál – Lambert → Phong (ZPG)

**Stav k 2027-01-02:** učební poznámka k probíhajícímu cvičení 6. Lambert s dvěma bodovými světly je v aktuálním kódu; Phong, Blinn-Phong a třída `Material` jsou zatím pouze předmětem analýzy a návrhu. Nezaměňovat popis principu s hotovou implementací.

## Směry a souřadnicové prostory

Uvažujeme výpočty ve světovém prostoru:
- `P`: světová poloha fragmentu (`worldPosition`);
- `N`: jednotková normála ve světovém prostoru (`normalize(worldSurfaceNormal)`);
- `L`: jednotkový směr **od fragmentu ke světlu**; bodové světlo `normalize(light.position - P)`;
- `C`: světová poloha kamery;
- `V`: jednotkový směr **od fragmentu ke kameře**; `normalize(C - P)`;
- `R`: směr ideálního odrazu dopadajícího paprsku `reflect(-L, N)`.

Při používání GLSL `reflect(I,N)` je `I` **směr dopadajícího** paprsku, tedy záporný vůči našemu `L`. V konvenci, kde `direction` směrového světla značí směr šíření paprsků, platí `L = -normalize(direction)`. Znaménko je dáno významem proměnné, ne grafickou konvencí samotnou.

Normálu je vhodné normalizovat ve fragment shaderu, protože interpolace mezi vrcholy obecně nezachová její jednotkovou délku. Při neuniformním škálování se používá normálová matice `transpose(inverse(mat3(modelMatrix)))`.

## Výpočet podle přednášky 5

\[
I_{ambient}=I_a r_a
\]

\[
I_{diffuse}=I_d r_d \max(0,\hat N\cdot\hat L)
\]

\[
I_{specular}=I_s r_s\left[\max(0,\hat R\cdot\hat V)\right]^s
\]

\[
I=I_{ambient}+I_{diffuse}+I_{specular}
\]

- `Ia`, `Id`, `Is` představují světelné intenzity či barevné příspěvky v dané zjednodušené rovnici.
- `ra`, `rd`, `rs` popisují odrazové vlastnosti **materiálu**.
- `s` (`shininess`) určuje ostrost zrcadlového odlesku.
- `V` ovlivňuje v lokálním Phongově modelu přímo **zrcadlovou** složku, nikoli ambientní nebo Lambertovu difuzní část.
- U více světel se obvykle sčítají jejich difuzní a zrcadlové příspěvky; konstantní globální ambient se nepřičítá jednou za každý bodový zdroj.

**Blinn-Phong** používá pro specular porovnání normály s jednotkovým half-vektorem `H = normalize(L+V)` namísto `dot(R,V)`. Porovnávání stejného číselného exponentu u obou modelů nemusí produkovat shodnou šířku odlesku. Tento model zatím nebyl implementován ani samostatně prokázán.

## Data, odpovědnosti a vztahy

- **Světlo:** vlastnosti zdroje (`position`, `direction`, `color`, `intensity`, typ; `radius` podle typu a zadání).
- **Materiál:** vlastnosti odezvy povrchu (odrazivosti a lesk). Student navrhl, aby `DrawableObject` **vlastnil** jednu instanci `Material` hodnotou (kompozice 1:1), zatím neimplementováno.
- **Kamera:** geometrický stav pozorovatele; její poloha je zdrojem `V`; v aktuálním `Camera.h` zatím není `getPosition()`.
- **ShaderProgram:** přenos relevantních hodnot do uniformů aktuálního GPU programu; nepřebírá vlastnictví světel či materiálů.
- **Fragment shader:** vlastní výpočet osvětlení nad daty dodanými uniformy a interpolovanými vstupy.

Obecná lekce: **kde informace vzniká, kdo ji vlastní, kdo ji pouze přenáší a kdo ji spotřebuje, jsou čtyři různá návrhová rozhodnutí.**

## Rozdíl mezi současným kódem a cílovým výpočtem

V `lambert.frag` je `ambient = vec3(0.1)` a `diffuse = diff * objectColor`, kde `objectColor` je konstanta. `Light` sice obsahuje `color/intensity`, ale `ShaderProgram::setLight` aktuálně předává pouze polohy a počet světel. **Existence členských proměnných není důkazem, že je shader používá.**

Úkol cvičení 6 vyžaduje samostatné programy Ambient, Lambert, Phong a Blinn-Phong, jejich ověření na čtyřech koulích kolem bodového světla a ve sluneční soustavě. Rozšíření na Directional/Spot/baterku náleží následující etapě cvičení 10, nikoli nutné podmínce aktuálního uzavření.

## Ověřovací otázky pro pozdější obhajobu

1. Proč `V` nevstupuje do Lambertovy difuzní složky?
2. Proč v `reflect` použijeme `-L` a kdy by opačné znaménko bylo správně?
3. Jak odlišit světelnou intenzitu od materiálové odrazivosti a jak by se změnil odlesk u dvou různých koulí?
4. Co znamená `shininess` a čím se liší `R` od Blinnova `H`?
5. Které hodnoty už jsou v C++ reprezentovány a které se opravdu dostávají do GLSL?

**Zdroje:** `ZPG_Prednaska_5.pdf`, zadání `ZPG_Home03.pdf`, aktuální `project/shaders/lambert.frag` a `project/ShaderProgram.cpp` na code commitu `c4cace3`; viz learning checkpoint `2027-01-02--du03-osvetleni-phong-a-material.md`.
