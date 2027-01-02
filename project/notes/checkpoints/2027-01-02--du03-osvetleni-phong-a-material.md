# Learning checkpoint – DU03: více bodových světel, Phongův model a návrh materiálu

**Datum:** 2027-01-02  
**Etapa diskuse:** přibližně 24. 12. 2026 – 2. 1. 2027  
**Navazuje na:** `2026-11-09--du03-ovladani-kamery-wasd-a-mys.md`  
**Ověřený GitHub HEAD před dokumentačním commitem:** [`c4cace3`](https://github.com/prezmyl/ZPG-computer-graphics/commit/c4cace3fed316e74ff4224cc5b9770c9c85ade20) (31. 12. 2026).  
**Zdroje:** aktuální diskuse a její dostupné pokračování; `project/AGENTS.md`, `project/README.md`, poslední checkpoint; `Light.h/.cpp`, `LightAnimation.h/.cpp`, `Scene.h`, `ShaderProgram.h/.cpp`, `DrawableObject.h/.cpp`, `Camera.h`, `Application.cpp`, `shaders/lambert.vert/.frag`, `shaders/normal.vert/.frag`; zadání `ZPG_Home03.pdf` (cvičení 6), přednáška 5 a zadání cvičení 10.

> **Hranice důkazů:** Posouzení současného kódu proběhlo z GitHubu; nebyl proveden nový nezávislý build ani runtime test. Student dříve potvrdil vizuální reakci na dvě bodová světla a poslal snímek. Nově uvažovaný `Material`, Phong a Blinn-Phong **nejsou implementovány**. Místní nepushnuté změny nelze vyloučit.

## STAV – implementace, ověření a požadavky

| Oblast | Implementováno v ověřeném commitu | Běhově ověřeno | Připraveno k odevzdání |
|---|---|---|---|
| Lambertův fragment shader, světové pozice a normály | Ano | Vizuální test studentem | Ne, cvičení 6 není dokončeno |
| Dvě bodová světla, `lightCount`, součet difuzních příspěvků | Ano | Student výslovně potvrdil dvě světla | Ne |
| Animace dvou světel pomocí `LightAnimation` | Ano | Chování světel pozorováno ve scéně | Ne |
| Konstantní ambientní program (samostatný) | Ne | Ne | Ne |
| Phong a Blinn-Phong shader programy | Ne | Ne | Ne |
| Materiál vlastnící instanci v `DrawableObject` | Návrh v diskusi, ne v kódu | Ne | Ne |
| Kamera – předání polohy do shaderu | Ne; `Camera.h` nemá `getPosition()` | Ne | Ne |
| Směrové světlo, reflektor a baterka z cvičení 10 | Ne | Ne | Ne |

**Aktuální data a vykreslení:**
- `Scene` vlastní `vector<unique_ptr<Light>>` a `vector<unique_ptr<Animation>>`; `LightAnimation` má nevlastnící `Light*`, mění jeho polohu pomocí `startPosition + speed * time`.
- `Scene::draw` předává světla do `DrawableObject::draw`; `DrawableObject` aktivuje `ShaderProgram`, předá model/view/projection a světla, pak deleguje vykreslení na `Model`.
- `ShaderProgram::setLight` předává `lightCount` a v cyklu **pouze** `lights[i].position`. `Light` uchovává i typ, směr, barvu, intenzitu a radius, ale nejsou do GPU předávány.
- `lambert.frag` počítá vektor `position - worldPosition`, normalizuje jej i normálu, akumuluje difuzní příspěvky a ambientní konstantu přidává jednou mimo cyklus. Zatím ignoruje barvu/intenzitu světel i materiálové parametry.
- `normal.frag` není požadovaný čistě ambientní shader; odvozuje odstín od normály. Slunce a Měsíc nyní používají tento shader.

**Rozhodnutí o rozsahu:** Během diskuse se rozpracovalo cvičení 10, ale dne 2. 1. padla dohoda nejprve **uzavřít cvičení 6** a teprve poté pokračovat směrovými světly, reflektorem a baterkou. Požadovaná uzavíraná verze má být reprodukovatelná (commit, případně tag), doložená testy a obhajitelná. Neoznačovat DU03 za dokončené na základě funkčního Lamberta.

## Samostatně prokázáno

1. **Rozlišení bodového a směrového světla:** student vlastními slovy uvedl, že bodové má polohu a směrové směr bez relevantní polohy. U směrového zdroje samostatně odvodil obrácení vektoru šíření paprsků pro vektor `L` ke zdroji; normalizace byla výslovně doplněna asistentem.
2. **Analýza přenosu do GLSL:** student rozpoznal, že `Light` již obsahuje reprezentaci mnoha potřebných hodnot, zatímco `ShaderProgram::setLight` odesílá jen pozice. Navrhl rozšířit přenos podle typu a GLSL výpočet podle typu; sám uvažoval o druhé vnořené smyčce a ptal se na jednodušší algoritmus. Jediný cyklus a obě varianty přenosu porovnal až asistent.
3. **Vztah Phonga a Lamberta:** po výkladu složek student sám identifikoval nutnost předat polohu kamery, vypočítat směr fragment–kamera, vytvořit další shadery, zachovat dosavadní Lambertův výpočet, doplnit koeficienty a zrcadlovou složku a aktualizovat rozhraní CPU–GLSL. Rozpoznal odlišnosti vzorců a aktivně doložil školní přednášku 5.
4. **Geometrie zrcadlového odlesku:** student správně určil, že porovnáváme **směr odraženého paprsku** a **směr od fragmentu ke kameře** a že rozhoduje úhel mezi nimi. Odpověď podpořil vlastní citací snímků přednášky.
5. **Vlastnictví materiálu:** student navázal na starší rozhodnutí, navrhl **kompozici `DrawableObject` → `Material` s kardinalitou 1:1**, a odůvodnil `Material material` uložený hodnotou: pro tento rozsah nepotřebuje adresní stálost ani polymorfismus. **Jde o samostatně formulovaný návrh, nikoli implementaci či otestovaný kontrakt.**
6. **Kritické řízení procesu:** student upozornil na předčasné přebírání architektonických rozhodnutí asistentem a na odklon od letošních zadání. Znovu vyžádal metodiku orientace–analýza–vlastní návrh a uzavírání jednotlivých verzí. Toto je doložená seberegulace výuky, ne technický důkaz zvládnutí shaderů.

## Pochopeno s vedením

- **Rozlišení složek Phongova modelu:** student původně předpokládal, že vektor ke kameře vstupuje do `Ia`, `Id` i `Is`. Asistent opravil: v základním lokálním Phongově modelu závisí na směru ke kameře **zrcadlová složka**, ambientní a difuzní nikoliv. Student následně správně pojmenoval odražený směr a směr ke kameře; samostatná aplikace do GLSL je neověřená.
- **Sémantika `reflect`:** podle konvence `L` od fragmentu ke světlu se do `reflect` předává `-L`; rozpor znamének mezi dvěma školními příklady objasnil asistent.
- **Světelná data vs. materiál:** přednáška 5 rozlišuje intenzity světla (`Ia, Id, Is`) a odrazivosti materiálu (`ra, rd, rs`) včetně exponentu lesku. Tuto mezeru upozornil asistent; student samostatně navrhl umístění materiálu v objektu.
- **Konstruktory světel:** student správně narazil na obtíž různých sad parametrů a sám rozpoznal potenciální užití Factory. Asistent vysvětlil, že dva konstruktory lišící se jen významem parametru `glm::vec3` nejsou přetížením; také rozdíl mezi statickou tovární metodou a vzorem GoF Factory Method. **Žádný Factory návrh nebyl přijat ani implementován.** Tato odbočka nyní není prioritou cvičení 6.
- **Jednotný přenos uniformů vs. větvení podle typu:** srovnání variant a optimalizaci neaktivních GLSL uniformů dodal asistent. V případě neaktivního členu může `glGetUniformLocation` vrátit `-1`; není automaticky důkazem chyby.
- **Čas a životnost animací:** z předchozí etapy se řešilo použití absolutního času, počáteční polohy a nevlastnícího ukazatele na světlo; samostatná konstrukce nové animace či cílený test jejího životního cyklu nejsou v této etapě doloženy.

## Vývoj pochopení a důležité korekce

1. Z prvního Lambertova osvětlení s pevnými hodnotami se vyvinula scéna s více světly reprezentovanými kolekcí v `Scene`; existující shader ale využívá pouze jejich pozici. **Reprezentace dat v C++ automaticky neznamená jejich použití na GPU.**
2. Při návrhu směrových světel student nejprve řešil typově specifické uniformy a konstruktor. Diskuse se příliš rozrostla k Factory a detailům inicializace; student upozornil, že tato architektonická odbočka není nyní potřebná. Návrat k cvičení 6 je vědomé prioritizační rozhodnutí.
3. Při přechodu na Phong student správně rozpoznal novou vazbu na kameru, ale zprvu nadhodnotil její vliv. Po opravě a práci s přednáškou odlišuje zrcadlový směr od geometrie difuzní složky.
4. Návrh materiálu vycházel z dřívější dohody o per-object stavu. Student sám vybral hodnotové uložení a odmítl bezdůvodný pointer/polymorfismus. Zatím nevymezil kompletní datový kontrakt `Material` ani skutečně nezapojil shader uniformy.
5. Metodické poučení: vysvětlení neznámého API/vzoru se nesmí změnit v předčasný návrh projektové architektury. Studentova i velmi abstraktní analýza má přednost.

## PRINCIP – přenositelné závěry

**Oddělení významových dat, vlastnictví a mechanismu přenosu.** Světlo popisuje zdroj osvětlení, materiál odezvu povrchu, kamera polohu pozorovatele; `ShaderProgram` data technicky přenáší a shader nad nimi počítá. Objekt nemusí vlastnit informaci jen proto, že ji zpracovává. Tento princip lze přenést i mimo grafiku na API adaptéry a výpočtové služby.

**Význam parametru není totožný s jeho C++ typem.** `glm::vec3 position` a `glm::vec3 direction` mají shodnou reprezentaci, ale různé invarianty a sémantiku; přetížení konstruktorů podle názvů parametrů nefunguje. Jedná se o obecný problém návrhu bezpečného rozhraní, nikoliv nutně důvod ihned zavádět Factory.

**Výuková priorita je odvozena z požadavku, ne z atraktivity abstrakce.** Před novou architekturou vyhodnotit konkrétní překážku aktuálního úkolu; funkčnost, test a obhajitelnost požadované verze mají přednost před nepovinným zobecněním.

## Potřebuje upevnit / zatím nevyhodnoceno

- **Material:** konkrétní členy (`ra, rd, rs, shininess`, případně barevné koeficienty), invarianty, konstrukce a účel; jak a kdy se hodnoty dostávají do správného shader programu. Ve verzi `c4cace3` třída `Material` ani její člen v `DrawableObject` neexistují.
- **Phongův specular výpočet:** samostatně zdůvodnit `reflect(-L, N)`, `dot(R,V)`, exponent, ošetření neosvětlené strany a normalizaci vektorů po interpolaci.
- **Blinn-Phong:** matematika half-vektoru a srovnání s Phongem zatím nevyhodnoceno.
- **Kamera a uniformy:** `Camera` aktuálně nemá getter polohy. Není zvoleno ani provedeno její předání v draw toku.
- **Světla:** `Light::direction` a `radius` nejsou inicializovány současným konstruktorem; `setLight` nepředává `type/color/intensity/direction/radius`. Při přechodu na plný datový kontrakt to vyžaduje bezpečné zacházení s neplatnými/nepoužívanými hodnotami.
- **Přenos a mezní stavy:** `lightCount` není omezen na velikost GLSL pole 10; při volání `setLight` u shaderu bez aktivního `lightCount` se vrací chybové hlášení a metoda končí. Test nulových, dvou a nadlimitních světel, nepoužívaných uniformů a různých shaderů není doložen. Nejde o automatický požadavek na okamžitý refaktoring.
- **Oddělení typů světel:** Point/Directional/Spot/flashlight z cvičení 10 jsou otevřené; rozhraní `Light` a uvedené enum hodnoty nejsou důkazem implementace.
- **Cvičení 6 – nesplněné:** ambient, Phong, Blinn-Phong, čtyři koule se světlem, správné shadery na Slunci/planetách, externí model, konkrétní resize demonstrace a odevzdávací artefakty.
- **Ověření:** kompilace, automatizované testy, ověření světel z více směrů a kritických úhlů ani samostatná ústní obhajoba v této etapě neproběhly; **zatím nevyhodnoceno**.

## DALŠÍ KROK – jedna činnost

**Student samostatně vymezí datové členy `Material` pro Phongův model podle přednášky 5 a jejich význam** (bez předčasného návrhu Factory a reflektoru). Následně proběhne stručné review a implementace v kontextu cvičení 6. Později ověřit na čtyřech koulích, připravit snímky a uzavřít reprodukovatelnou verzi.

## Důkazy

- [`2697ebb`](https://github.com/prezmyl/ZPG-computer-graphics/commit/2697ebb0b8c7d5e64e2d9357146e38eefcdfa2c2), [`d08153e`](https://github.com/prezmyl/ZPG-computer-graphics/commit/d08153e1149cb2ab35c30b24da5e630b1ce04ba7) – úpravy Lambertova shaderu a příspěvků světel.
- [`a61161c`](https://github.com/prezmyl/ZPG-computer-graphics/commit/a61161c9c6f2f15c682c73a018ef5f4a01d497a7) – `setLight` a `lightCount`.
- [`c4cace3`](https://github.com/prezmyl/ZPG-computer-graphics/commit/c4cace3fed316e74ff4224cc5b9770c9c85ade20) – dvě světla a dvě animace v `Application`.
- Diskuse: student potvrdil „jj je to ze dvou svetel“, sám popsal charakter Point/Directional a význam obráceného vektoru; navrhl přenos dat a nové shadery pro Phong; upozornil na nepřesné vedení výuky; odůvodnil kompozici `DrawableObject`–`Material`.
- Přednáška 5 (vzorce ambient/diffuse/specular, `reflect`, `shininess`) a letošní zadání cvičení 6 (samostatné shader programy, scéna čtyř koulí, Slunce/planety, resize).

**Rozsah změny:** pouze dokumentace `project/notes/` a mapa `project/README.md`. Žádný zdrojový kód, shadery, CMake, modely ani diagramy nejsou tímto checkpointem měněny.
