# ZPG – mapa znalostí

Tento soubor je průběžná mapa aktuálního pochopení získaného při práci na projektu ZPG.

Zdrojový kód a Git historie ukazují, **co se změnilo**. Checkpointy a konceptové poznámky zachycují, **proč se to změnilo a co bylo pochopeno**.

**Aktuální priorita (2. 1. 2027):** dokončit **cvičení 6** (ambientní, Lambertův, Phongův a Blinn-Phongův model, čtyři koule, sluneční soustava, test změny poměru stran), uzavřít reprodukovatelnou verzi a teprve poté pokračovat v cvičení 10 (směrové světlo, reflektor, baterka). Doložený code HEAD před dokumentačním checkpointem: [`c4cace3`](https://github.com/prezmyl/ZPG-computer-graphics/commit/c4cace3fed316e74ff4224cc5b9770c9c85ade20). [Nový checkpoint](notes/checkpoints/2027-01-02--du03-osvetleni-phong-a-material.md) · [Koncept osvětlování a materiálu](notes/concepts/osvetleni-lambert-phong-a-material.md).

## Aktuální stav

### Samostatně prokázáno

- **DU03 – světla a Phongův model (2. 1. 2027):** student rozlišil bodový zdroj (poloha) a směrový zdroj (směr), vlastními slovy odvodil opačný směr paprsku pro Lambertův vektor k vysílači, identifikoval potřebu polohy kamery a význam úhlu mezi odraženým směrem a směrem k pozorovateli. Navrhl rozšíření datového toku C++–GLSL a samostatné shadery. Jde o návrhové porozumění, ne ještě implementaci Phonga.
- **DU03 – materiál (2. 1. 2027):** samostatně navrhl kompozici `DrawableObject`–`Material` 1:1 a hodnotový člen `Material material`, protože zatím není důvod pro polymorfismus či stabilní adresu materiálu. Návrh není v aktuálním kódu implementovaný.
- **DU03 – více bodových světel (31. 12. 2026):** funkční předání počtu/pozic a součet příspěvků světel v Lambertově shaderu; student výslovně vizuálně potvrdil účinek dvou světel. Samostatnost každého detailu implementace není bez dalších důkazů automaticky prokázaná.

- **DU03 – ovládání kamery (7.–9. 11.):** student samostatně zdůvodnil oddělení GLFW od `Camera`, zvolil `direction` jako zdroj pravdy (yaw/pitch lze dopočítat), experimentoval s `getActiveScene(): Scene&` a po skutečné zkušenosti s omezeným kurzorem navrhl použití `GLFW_CURSOR_DISABLED`. Úspěšné chování WASD a myši výslovně potvrdil; poznání konkrétních GLM/GLFW detailů bylo kombinací vlastní práce a nápověd.

- **DU03 – kamera (1.–5. 11.):** student samostatně identifikoval potřebu pohyblivé kamery před osvětlením, zdůvodnil FPS pohyb s konstantním směrem, rozdělil `Application`/ `Camera`/ `ShaderProgram` podle odpovědností a zvolil samostatnou kameru jako součást každé `Scene`. Poznal, že první `Camera&` jako člen scény sdílí jeden objekt; následně vlastními slovy dovodil nezávislé kopie hodnotového členu z jedné výchozí lokální kamery. Konkrétní C++ konstrukce a GLM byly průběžně vysvětleny s vedením.


- **DU02 (28. 10.) – asociativita a přenos modelové matice:** student vlastním vyjádřením správně odvodil, že jiné závorkování stejného řetězce matic nemění matematický výsledek, a že složená `modelMatrix` se nahraje do GPU pro všechny vrcholy konkrétního vykreslovaného objektu. Neprokazuje to ještě samostatné sestavení nového pořadí transformací.
- **DU02 (28. 10.) – aktivní porovnání přístupů:** student sám připomněl `T(P)*R*T(-P)` pro rotaci kolem obecného bodu a rozpoznal, že ho musí sladit s lokálním transformačním řetězcem planet. Samostatné zdůvodnění rozdílu zatím neověřeno.
- **DU02 (28. 10.) – rozpoznání meze implementace:** student výslovně upozornil, že dynamická je zatím jen `Rotation`, a ptal se na translaci a škálování. Nepokládáme to za důkaz samostatného návrhu těchto animací.

- **DU02 – návrh více scén (27. 10.):** student bez nabídnutých typů navrhl kolekci (např. `vector`) a samostatnou členskou proměnnou pro výběr aktivní scény. Na základě vlastní úvahy zpochybnil dědičnost `ForestScene`/`SolarSystemScene` a upozornil, že společná `Scene` by neměla obsahovat všechna konkrétní pravidla.
- **DU02 – přístup ze vstupu:** jako část řešení přístupu ke stavu `Application` ze statického callbacku student sám navrhl veřejný getter/setter. Specifický GLFW user-pointer mechanismus dodal asistent.

- **DU02 (27. 10. – dynamická transformace):** student vlastními slovy správně popsal ownership `Scene → DrawableObject → Transformation/Composite → Rotation`, rozlišil použití sdílených `Model*/ShaderProgram*` a navrhl nevlastnící přístup nebo alternativu getterů.
- **DU02 (27. 10.):** bez podání hotového řešení zrekonstruoval tok `Scene::draw → DrawableObject::draw → Transformation::getMatrix → ShaderProgram::setMat4 → Model::draw/glDrawArrays` a správně odvodil, proč po `setAngle` není nutný nový `setTransformation`.

- DU02: správně vysvětlena asociativita a jednotková matice jako neutrální prvek; rozlišen parametr posunu od jeho matice a aplikace na vrchol.
- DU02: u vnořeného Composite rozpoznáno, že stejné polymorfní rozhraní `getMatrix()` stačí i bez rozpoznávání konkrétního potomka; zvolen přístup `Rotation` dostává nový úhel zvenčí.

- Rozdělení monolitického OpenGL programu podle odpovědností: režie aplikace, geometrie, shadery, shader program a vyšší koordinace vykreslování.
- VAO/VBO jsou součástí geometrické reprezentace; `modelMatrix` naopak popisuje konkrétní instanci objektu.
- Geometrie a shader program mohou být sdílené mezi více objekty, zatímco transformační stav je per-instance.
- `Model::draw()` může používat vlastní členský `vertexCount`; není nutné jej při každém volání znovu předávat.
- Pro DU1 bylo vědomě rozhodnuto nezavádět `Scene` předčasně.

### Pochopeno s vedením

- **DU03 – Phongovy složky (2. 1. 2027):** počáteční domněnka, že směr ke kameře ovlivňuje `Ia`, `Id` i `Is`, opravena: v základním lokálním modelu je přímo pozorovatelsky závislá zrcadlová složka; při konvenci `L` ke světlu používá GLSL `reflect(-L,N)`. Student správně následně popsal odražený směr a směr ke kameře.
- **DU03 – oddělení světla a materiálu:** přednáška 5 rozlišuje intenzity zdrojů a odrazivosti povrchu, včetně `shininess`. Asistent upozornil, že členy `Light` nestačí pro kompletní Phongův materiál. Rozhodnutí o vlastnictví materiálu formuloval student.
- **DU03 – konstrukce různých světel:** student rozpoznal možnou Factory, ale rozdíl mezi přetíženými konstruktory, pojmenovanými statickými továrními metodami a GoF Factory Method objasnil asistent; není důvod zavádět Factory jen kvůli aktuálnímu úkolu.

- **DU03 – časování a posun (7. 11.):** první `long` a neinicializované `lastTime` nahrazeno po review inicializovaným `double` časem a `deltaTime` v sekundách; vyřešeno znaménko W/S, XZ projekce směru, `cross(forward, up)` pro pravý vektor a A/D. Samostatné znovuodvození vektorů neověřeno.
- **DU03 – rotace a myš (7.–9. 11.):** student implementoval `rotate()` s yaw/pitch odvozenými z `direction`; s vedením opravil míchání stupňů/radiánů a volání rotace v každém snímku. V `onMouseMove()` byly opraveny lokální stavy `firstMouse/lastMouseX/Y` a zapomenutá aktualizace referenční polohy. Po registraci callbacku a povolení disabled cursor uživatel potvrzuje funkční ovládání.

- **DU03 – implementace kamery:** `getCenter`, `glm::lookAt`, `glm::perspective`, `const` gettery; `Scene(const Camera&)` s vlastním hodnotovým členem `Camera camera` a nevlastnícím `getCamera(): Camera&`. Asistent objasnil rozdíl směru a bodu, dangling referenci původní lokální kamery a include konflikt GLAD/GLFW. Student změny implementoval a pushnul.
- **DU03 – render-loop uniformy:** `viewMatrix` a `projectionMatrix` se nyní předávají přes `ShaderProgram::setMat4` každý snímek; potřebu přesunout nahrání z prostoru před smyčkou vysvětlil asistent.


- **DU02 (28. 10.) – sluneční soustava a skládání transformací:** Slunce, Země a Měsíc mají správné transformační řetězce, ale konkrétní vzorec a kód Měsíce dodal na žádost asistent. Student výsledek integroval a pushnul; samostatná konstrukce hierarchických matic zatím nebyla prokázána.
- **DU02 (28. 10.) – pořadí matic:** výslovně přiznaný zmatek mezi pořadím přidávání do Composite, násobením matic a působením na vrchol byl vysvětlen na `R*T` a `T*R`. Další samostatný příklad je potřebný.
- **DU02 (28. 10.) – statické a dynamické parametry:** rozdělení `Transformation` jako zdroje aktuální matice a `Animation` jako pravidla změny stavu bylo vysvětleno i pro možnou animovanou translaci a škálování; tyto animace zatím nejsou implementované.

- **DU02 – animační komponenty a polymorfismus (27. 10.):** vytvořeny `Animation` a `RotationAnimation`, přidány `Scene::addAnimation()` a `Scene::update(time)`. Mechanismus kompozice animací a doporučené rozhraní dodal asistent; student implementoval a pushnul jednotlivé etapy.
- **DU02 – přepínání scén (27. 10.):** `Application` vlastní `vector<unique_ptr<Scene>>`, vybírá `activeSceneIdx`, callback získává `Application*` přes GLFW window user pointer. Konkrétní API, práce s `.get()` a nutnost kontroly indexu byly vysvětleny s vedením.
- **DU02 – oprava lifetime chyb:** první verze přesunula `sceneForest` do kolekce před jejím dalším používáním; s vedením přesunuta registrace na konec konstrukce scény. Destruktor nyní používá `scenes.clear()` místo resetu jediné aktivní scény.

- **DU02 (27. 10. – první animace):** rozlišení jednorázového `createResources()` od aktualizace v `run()`; použití nevlastnícího `Rotation*` získaného přes `.get()` před `std::move()`; oprava původního `nullptr` a změna pořadí matic na `T * R * S` (Scale → Rotation → Translation, osa Y). Konkrétní opravy poskytl asistent, student je integroval a funkčnost potvrdil.

- DU02 (15. 10.): zprovozněno předání `modelMatrix` do vertex shaderu přes `ShaderProgram::setMat4()` a nové `DrawableObject::draw()`. Implementace vznikala po vysvětlení jednotlivých OpenGL funkcí a po nápovědách k rozdělení odpovědností.
- DU02: v první verzi `DrawableObject` student duplikoval Composite kolekcí transformací a `Model` přímým OpenGL draw; s vedením opraveno na jedinou vlastněnou `Transformation` a volání `Model::draw()`.
- DU02: v `Application` opraveno předání nevlastnících adres přes `.get()` oproti předání vlastnictví transformace přes `std::move()`. Student potvrdil fungující vykreslení jedné instance.

- DU02: vytvořeny konkrétní `Transformation`, `Translation`, `Rotation`, `Scale` a `CompositeTransformation`; podoba rozhraní, GLM API a algoritmus Composite však byly z velké části dodány s vedením.
- DU02: samostatně zdůvodněno oddělení výpočtu transformační matice od jejího použití při vykreslování; rozpoznána potřeba nezávislého mutable transformačního stavu objektů.
- DU02: s vedením opraveno chybné rozhraní první `Translation` (`mat4` a `getTranslation()`), osvojeny `glm::vec3`, jednotková `glm::mat4`, `getMatrix() const override`, radiány a přenos ownershipu přes `std::move`.
- DU02: správné pořadí násobení v Composite bylo zvoleno mezi předloženými variantami a implementováno; první chybějící `return result;` odhalil asistent a student opravil.

- Rozlišení „koordinátor rozhoduje co/kdy“ vs. „specializovaný objekt ví jak“.
- Forward declaration pro `GLFWwindow*` a omezení závislostí hlaviček.
- Rozdíl mezi lokální a členskou proměnnou na příkladu zastínění `window`.
- VBO jako OpenGL handle, nikoli velikost dat.
- Ztráta informace o velikosti C pole po převodu na pointer a důsledky pro `sizeof(points)`.
- Rozdíl mezi počtem vertexů, počtem `float` hodnot a velikostí dat v bajtech; pro aktuální layout je jeden vertex `6 * sizeof(float)`.
- Význam `stride` a `offset` v `glVertexAttribPointer` pro layout `position.xyz + color.rgb`.
- Použití `const float*` a member initializer listu v konstruktoru `Model`.
- U `Shader` rozlišení trvalého stavu (`id`) od dočasných dat konstrukce (typ, cesta, source, compile status, log).
- U `ShaderProgram` rozlišení kompilovaného shaderu od slinkovaného programu, použití vstupních `Shader` objektů přes `const&` a hranice cleanupu podle ownershipu.

### Potřebuje upevnit

- **Cvičení 6 (aktuální blokující požadavky):** samostatný ambientní shader, Phong, Blinn-Phong, čtyři koule se středovým bodovým světlem, aktualizace sluneční soustavy, přidaný model a prokazatelné testy resize. `normal.frag` není čistě ambientní shader. Materiál i kamera-position uniform jsou dosud jen návrh.
- **GLSL/uniformy světel:** `Light` již uchovává více parametrů, ale `setLight` do shaderu předává pouze `lightCount` a polohy; `direction/radius` nejsou v současném konstruktoru inicializované. Ověřit bezpečný kontrakt a limit GLSL pole 10, nepovažovat řešení cvičení 10 za hotové.
- **Matematika odlesku:** samostatně implementovat a vysvětlit znaménko v `reflect(-L,N)`, normalizaci, exponent lesku, ošetření neosvětlené strany a Blinnův half-vektor. Nový build a cílené runtime testy zatím nevyhodnoceny.

- **DU03 – kamera (stav 9. 11.):** základní WASD, rozhlížení myší a resize callback jsou **implementované a uživatelem funkčně ověřené**. Zbývá samostatně upevnit `direction`/yaw/pitch, pořadí `cross`, správné jednotky a rozdíl `getActiveScene(): Scene&` vs. návrat `Scene` hodnotou.
- **DU03 – okrajové případy:** diagonální W+D má přibližně √2násobnou rychlost, případný svislý/nulový `direction` v konstruktoru není ošetřen; nemáme reset `firstMouse` po ztrátě fokusu ani převzetí počáteční velikosti přímo z framebufferu.
- **DU03 – ověření:** test fungování po zúžení okna a rozhlížení myší potvrdil student. Nezávislý build, cílený test různých stavů dvou kamer a krajních vstupů nejsou doloženy.


- **Opravená chyba (commit `897793f`):** `setActiveScene(idx)` nyní kontroluje vstupní `idx < scenes.size()`; cílený test chování při prázdné kolekci a obecné životnosti scén zatím není doložen.
- **DU02 – vlastnictví a runtime lifetime:** samostatně vysvětlit použití `unique_ptr` po `std::move`, podmínku platnosti nevlastnícího `Rotation*` při odebrání objektu, pořadí zániku `animations`/ `objects` a `scenes.clear()`.
- **DU02 – transformační řetězec:** samostatně spočítat `R*T` a `T*R` na bodu; odlišit vložení transformací, zápis jejich součinu a skutečné působení na vrchol. Vysvětleno s vedením.
- **DU02 – nové animační rozhraní:** bez nápovědy navrhnout jiný druh animace, obhájit absolutní čas proti `deltaTime` a vyhodnotit chování při přepnutí neaktivní scény.

- DU02: vztahy typový (IS-A), strukturální (HAS-A/USES-A) a ownership/lifetime, polymorfní vlastnictví prostřednictvím abstraktní třídy – vysvětleno s vedením, samostatné použití zatím neověřeno.
- DU02: `CompositeTransformation::getMatrix()` už existuje a vrací matici, ale samostatné odvození algoritmu i jeho jednotkové/běhové testy jsou zatím nevyhodnocené.
- DU02: propojení `DrawableObject` → `ShaderProgram` → `modelMatrix` už student vyzkoušel funkčně; samostatná obhajoba uniform API, lifecycle a ownershipu je stále k upevnění.
- DU02: funkční rotace v lese i několik animací ve sluneční soustavě; **k upevnění:** samostatný návrh další animace, životnost nevlastnících odkazů při odebrání objektu a odvození správného pořadí matic.
- DU02: důvod destrukce `DrawableObject` před `Model`/`ShaderProgram` – kód má správné pořadí, ale komentář mylně uvádí, že `DrawableObject` oba objekty vlastní; tento mentální model je potřeba ověřit a opravit.

- Samostatné odvození stride a offsetů u jiného vertex layoutu než současného `position + color`.
- Základní RAII lifecycle pro DU1 je funkční: GPU resources vznikají po vytvoření contextu a jsou explicitně zničeny před zničením window/contextu.
- Ownership/lifecycle `Shader`, `ShaderProgram` a `Model` je prakticky implementovaný, ale zatím převážně pochopený s vedením; je potřeba jej později samostatně zopakovat.
- Uniformy: rozdíl mezi location uloženou vůči programu a významovou hodnotou vlastněnou objektem/scénou.
- `Application` nyní vyjadřuje jednoznačné vlastnictví `Model` a `ShaderProgram` přes `std::unique_ptr`; případné skutečné shared ownership je zatím nevyhodnoceno.

### Další procvičení

- **Nejbližší konkrétní krok (2. 1. 2027):** student sám vymezí minimální datový obsah `Material` pro Phongův model dle přednášky 5 a jeho význam; poté review a implementace. Neotevírat zatím reflektor, baterku ani Factory.
- **Po implementaci:** porovnat čtyři modely na požadovaných koulích, zkontrolovat změnu poměru stran, dokumentovat běhové ověření a obhájit volbu uniformů; uzavřít code verzi (commit, případně tag).

- **Nejbližší krok DU03 (9. 11.):** základní navigace je uzavřená podle uživatelského testu. Přejít k zadání osvětlení a před implementací samostatně navrhnout, kde bude světlo a jeho parametry, kdo předá údaje shaderu a co se počítá ve vertex/fragment shaderu. Později procvičit výjimečné stavy myši/rychlosti a odlišnou kameru každé scény.


- **Historický úkol DU02:** zkontrolovat `souhrn.txt` a požadované snímky; **aktuální priorita DU03:** pokračovat osvětlením a potřebnými normálami/shadery. Resize a WASD + myš jsou už uživatelem ověřené.
- **Odložené:** rotující 3D login POL0511 (bod 7 je vědomě nesplněný; chybí Blender a místo na instalaci).
- Později procvičit bez nápovědy obecnou rotaci kolem bodu vs. oběh pomocí lokální soustavy a případnou animovanou translaci/škálování.

- DU02: bez nápovědy vysvětlit a otestovat pořadí `T*R` proti `R*T` na konkrétním vrcholu, prázdný a vnořený Composite.
- DU02: doplnit CPU testy transformací a Composite (včetně vnoření), samostatně navrhnout aktualizaci více rotací a vyzkoušet změnu scény při existujícím nevlastnícím `Rotation*`.
- DU02: bez nápovědy vysvětlit `.get()` vs. `std::move()`, uniform location vs. hodnotu a správnou příčinu pořadí destrukce.
- Opravit deployment GLSL v CMake, aby změny shaderu nemusely vyžadovat ruční Reload CMake.

- U dalšího vertex layoutu samostatně určit počet hodnot, velikost v bajtech, stride a offsety.
- U dalšího resource-owning typu samostatně odvodit ownership, konstrukční závislosti, copy/move politiku a pořadí destrukce.
- Později nahradit `exit(EXIT_FAILURE)` propagací chyby kompatibilní s RAII.
- Pro více animací ověřit rozdělení řízení času mezi `Application`, `Scene` a jednotlivé `Animation`; současná `Scene` již má `addAnimation()` a `update()`.

## Generalizovatelné programovací a návrhové principy

- **Významová data vs. technický přenos:** Light popisuje zdroj, navržený Material odezvu povrchu, Camera pozorovatele; ShaderProgram jejich uniformy jen předává, není jejich vlastníkem. Rozlišit navržené a již implementované vztahy.
- **Význam parametru před typem:** `position` a `direction` jsou oba `glm::vec3`, ale odlišují se významem; pouhé přejmenování parametrů nezakládá přetížení. Volit další abstrakci až podle konkrétní překážky.
- **Požadavek → implementace → ověření → obhajoba:** vyzkoušený Lambert ani návrh materiálu nejsou dokončením cvičení 6; reprodukovatelnou verzi uzavírat podle skutečného zadání.

- **Událost → interpretace → doménová operace:** GLFW čte klávesy a myš, Application převádí pixely/sekundy na požadovaný pohyb, Camera zná pouze prostorové operace bez závislosti na GLFW.
- **Přírůstky vyžadují udržovaný referenční bod:** `now-lastTime` i `x-lastMouseX` jsou změny jen tehdy, když po zpracování aktualizujeme minulou hodnotu. Scope proměnné musí přežít mezi událostmi, pokud to vyžaduje její význam.
- **Odděl fyzikální/geometrické veličiny a jednotky:** směr pohledu není směr chůze v XZ, pixely nejsou radiány a rychlost za sekundu se násobí `deltaTime`. Správný typ `float` bez správné jednotky nic nezaručuje.

- **Nejdřív sémantika vztahu, pak C++ zápis:** kompozice `Scene`–`Camera` znamená vlastní identitu a životnost; hodnotový člen je zde jednodušší než `unique_ptr`. Parametr `const Camera&` může sloužit pro inicializační kopii, getter `Camera&` pro nevlastnící přístup.
- **Událost → stav → odvozený výsledek → konzument:** GLFW přinese rozměry, `Camera` drží `aspectRatio`, GLM vypočítá projekci, `ShaderProgram` přenese uniform; CPU změny se samy na GPU nepropíší.
- **Transitivní závislosti hlaviček ovlivňují i cizí překladové jednotky:** vložení hodnotového členu `Camera` do `Scene` vynutilo `#include "Camera.h"`, jenž zprvu zbytečně načítal GLFW a vyvolal konflikt `GL/gl.h` s GLAD.


- **Rozlišuj sestavení operace od její aplikace:** Composite ukládá `T → R` a sestaví `R*T`, GPU tento součin aplikuje jako `R*(T*p)`. Asociativita dovoluje závorkování, ne změnu pořadí faktorů.
- **Lokální souřadnice snižují potřebu kompenzačních transformací:** model kolem lokálního počátku lze otočit a umístit; obecná rotace světového bodu kolem `P` má tvar `T(P)*R*T(-P)`.
- **Možnost animace a skutečná animace nejsou totéž:** společné `getMatrix()` podporuje obě varianty; časově měníme jen parametry `Rotation`. Přidat `TranslationAnimation` a `ScaleAnimation` by šlo bez změn `Composite`, ale zatím není potřeba.

- **Proměnlivé chování lze skládat, ne dědit celé kontejnery:** různé instance `Scene` mohou obsahovat odlišné `Animation` implementující jednotné `update(time)`. Tím se zabrání pravidlům typu `if(sceneType)` v obecném kontejneru.
- **Vlastnictví, aktuální volba a možnost přístupu jsou různé vztahy:** `scenes` vlastní objekty, `activeSceneIdx` pouze vybírá a `glfwGetWindowUserPointer` poskytuje nevlastnící přístup k aplikaci.
- **Při změně validuj nový požadavek, ne dosavadní hodnotu:** `setActiveScene(idx)` musí ověřit parametr `idx`, ne `activeSceneIdx`; původní chyba byla opravena commitem `897793f`.
- **Přesun vlastnictví mění platnost vlastnícího handle, ne adresu objektu:** po `std::move(unique_ptr)` původní `unique_ptr` objekt nevlastní; dříve získaný raw pointer může zůstat platný, dokud pointee existuje.

- **Odděl změnu stavu od výpočtu odvozeného výsledku a jeho použití:** úhel `Rotation` se mění v čase, `getMatrix()` jej při kreslení převádí na matici a `DrawableObject` ji předává do GPU; není nutná duplicita uložené matice či nový `setTransformation()`.
- **Vlastník a pozorovatel mohou být různé objekty:** `unique_ptr` řídí zánik, raw pointer umožní přístup; po přesunu `unique_ptr` pointee zůstává, po zániku vlastníka však pozorovatel nesmí být použit.
- **Rozlišuj lokální rotaci a oběžný pohyb:** u sloupcových vektorů `T * R * S` značí jiný pohyb než `R * T * S`; pořadí skládání vyjadřuje požadovanou sémantiku, ne jen technický detail.

- **Životnost informace určuje místo uložení:** co musí přežít jedno volání a tvoří stav objektu, patří typicky do členské proměnné; krátkodobé pomocné údaje patří do lokálních proměnných; vstup použitý jen pro jednu operaci nemusí objekt uchovávat.
- **Koordinátor rozhoduje co a kdy, specializovaný objekt zná jak:** např. vyšší vrstva rozhodne, že se model vykreslí nebo shader použije, ale `Model` a `ShaderProgram` znají konkrétní OpenGL mechanismus.
- **Odpovědnost má následovat důvod ke změně:** VBO/VAO patří ke geometrii, protože se mění spolu s reprezentací modelu; transformační stav naopak popisuje konkrétní instanci objektu.
- **Rozhraní musí respektovat významové jednotky API:** počet vertexů, počet hodnot a počet bajtů nejsou zaměnitelné, i když jsou všechny reprezentovány číslem.
- **Nezavádět abstrakci bez problému, který řeší:** `Scene` a `DrawableObject` byly odloženy, dokud pro ně nevznikne skutečná odpovědnost.
- **Procedurální kód převádět do OOP podle odpovědností, ne podle bloků řádků:** najít důvod ke změně, vstupy, závislosti, ownership, trvalý stav a minimální veřejné rozhraní.
- **Použití není vlastnictví:** objekt nemá řídit životní cyklus závislosti jen proto, že ji při své práci potřebuje.
- **Cleanup následuje ownership:** prostředek má být uvolněn vlastníkem v okamžiku odpovídajícím jeho životnímu cyklu.
- **RAII není jen destruktor:** resource-owning typ musí řešit i copy/move semantiku a závislosti potřebné při destrukci.
- **Typ pointeru je důsledek ownershipu a životnosti:** `unique_ptr` vyjadřuje jednoho vlastníka a umožňuje odložený vznik/zánik objektu.
- **Ownership a dependency jsou odlišné vztahy:** objekt může resource vlastnit a současně při jeho cleanupu záviset na jiném živém systému.
- **Konstrukce a destrukce mají pořadí odvozené ze závislostí:** OpenGL resources musí vzniknout po contextu a zaniknout před ním.
- **Scope modeluje životnost:** krátkodobé objekty mají zůstat lokální, dlouhodobý stav má být uložen jen tam, kde je skutečně potřeba.
- **Fáze s různým důvodem ke změně lze oddělit metodou dříve než novou třídou:** `initialize()` řeší infrastrukturu, `createResources()` GPU obsah.
- **Compiler chyby analyzuj přes include/instantiation řetězec:** hledej skutečný mechanismus chyby, ne pouze poslední řádek diagnostiky.

- **Rozlišuj typ, vazbu a vlastnictví:** IS-A určuje substituovatelnost, HAS-A/USES-A spolupráci a ownership zánik; v DU02 byl princip vysvětlen na `DrawableObject` a `Transformation`, samostatné upevnění ještě čeká.
- **Stejné parametry nejsou stejná instance:** dvě rotace o stejném úhlu mohou být nezávislé, sdílená mutable rotace přenáší změny mezi uživateli.

- **Parametry jsou zdrojem pravdy, matice je odvozený výsledek:** u elementárních transformací DU02 jsou uloženy `vec3`/`float`, `getMatrix()` vypočítá `mat4`.
- **Pořadí je součástí kontraktu skládání:** výsledek transformací závisí na pořadí členů; Composite používá jednotné polymorfní rozhraní pro část i celek.
- **Význam dat a mechanismus jejich přenosu jsou různé odpovědnosti:** `DrawableObject` má modelovou transformaci, `ShaderProgram` umí obecně nastavit uniform a `Model` zná vykreslení geometrie.
- **Skutečně použité runtime soubory je nutné ověřit:** starý GLSL shader v build adresáři může přežít recompilaci C++; CMake konfigurace, kopírování a runtime načtení nejsou totéž.

## Aktuální architektonický stav

**DU03 – základní FPS navigace (ověřený GitHub HEAD `5a972baa`, 9. 11. 2026):**

- `Application::run()` čte držené W/S/A/D přes GLFW a používá `speed * deltaTime`; `Camera` udržuje `position` a `direction`, poskytuje `moveForward` a `moveRight` pro pohyb v XZ.
- `Application::onMouseMove()` uchovává předchozí pozici kurzoru v členském stavu, počítá sousední delty, převádí je na radiány a volá `Camera::rotate`. GLFW kurzor je v `GLFW_CURSOR_DISABLED`, takže otáčení není omezeno okrajem okna.
- Framebuffer resize aktualizuje viewport i `aspectRatio` všech scén. Každá `Scene` má svou hodnotovou `Camera`, `getActiveScene(): Scene&` a `getCamera(): Camera&` jsou nevlastnící reference.
- Uživatel potvrdil základní běhovou funkčnost; **asistent test neprováděl**. Není dořešena diagonální rychlost, ztráta fokusu, validace nenulového `direction` a počáteční skutečné rozměry framebufferu. **Další hlavní etapa:** DU03 osvětlení. Podrobnosti v `notes/checkpoints/2026-11-09--du03-ovladani-kamery-wasd-a-mys.md`.

**DU03 – předchozí milník: kamera v jednotlivých scénách (commit `3b218847`, 5. 11. 2026; navazující úpravy popsány výše):**

- `Camera` obsahuje pozici, směrový a up vektor a parametry perspektivy; matice počítá z hodnot (GLM `lookAt`/`perspective`).
- Každá `Scene` vlastní **vlastní kopii** kamery jako `Camera camera`, vytvořenou z počáteční `const Camera&`; `getCamera()` vrací nevlastnící `Camera&`. Dosud mají všechny scény shodné počáteční nastavení.
- `Application` odvozuje `direction=normalize(target-position)` a před každým `Scene::draw()` aktualizuje `viewMatrix`/`projectionMatrix` uniformy v aktuálně jediném `ShaderProgram`.
- **Nedokončeno:** framebuffer resize není napojen na kamery (callback jen `glViewport`), `Camera::resize` neošetřuje nulovou výšku; není ovládání WASD/myší ani osvětlení. Po opravě GLAD/GLFW není doložen nový úspěšný build. Detail a důkazy: `notes/checkpoints/2026-11-05--du03-kamera-vlastnictvi-a-aktualizace-matic.md`.

**DU02 – historický stav před kamerami (ověřený GitHub commit `b9a53b6`, 28. 10. 2026):**

- `Application` vlastní `vector<unique_ptr<Scene>>`, modely stromů, keřů a koule, plus sdílený `ShaderProgram`; aktivní `Scene` vybírá `activeSceneIdx`. Pro klávesy 1/2/3 callback používá GLFW window user pointer a veřejnou metodu `setActiveScene()`. Index se kontroluje správně.
- `Scene` je stále **konkrétní třída** vlastnící `vector<unique_ptr<DrawableObject>>` a `vector<unique_ptr<Animation>>`; vykonává `update(time)` a `draw()`. `RotationAnimation` má nevlastnící `Rotation*` a časově mění úhel.
- **Scéna 1 – les:** 20 stromů a 30 keřů, vlastní modelové transformace, jedna rotující instance stromu.
- **Scéna 2 – login:** pouze prázdný placeholder. Rotující 3D login nebyl vytvořen; bod 7 DU02 je **vědomě nesplněný** kvůli momentálně nedostupnému Blenderu a prostoru pro instalaci.
- **Scéna 3 – sluneční soustava:** Slunce, Země a Měsíc používají společnou `sphereModel` a vlastní `CompositeTransformation`; Země se otáčí kolem vlastní osy a obíhá Slunce, Měsíc obíhá Země a spolu s ní Slunce. Oběh Země je ve transformaci Měsíce replikován synchronizovanou rotací (není parent-child scene graph). Commit obsahuje snímek `pol0511_8.png`.
- Dynamické jsou **rotace**, nikoli translace či měřítko. Pro geometrie se při `DrawableObject::draw()` vždy sestaví aktuální `modelMatrix` a nahraje do GLSL.
- Destruktor explicitně uvolňuje všechny scény, potom shader program a modely před zánikem OpenGL contextu. Při runtime odebrání objektu by však nevlastnící animační `Rotation*` mohl být neplatný; takové odebírání aplikace neimplementuje.
- Přepínání/pohyb má podle uživatele funkční výsledek; nezávislý build ani test asistenta neproběhl. Pro DU03 zbývá implementovat osvětlovací shadery a správný aspect ratio po změně rozměrů okna.

**DU02 odevzdání:** aktualizovaný školní souhrn je v `project/souhrn.txt`; aktuální seznam snímků zahrnuje `pol0511_4a.png`, `pol0511_4b.png`, `pol0511_6.png`, `pol0511_8.png`. Úplnost a naming dle požadavků zadání je nutné ještě zkontrolovat.

## Oblasti

Mapa se bude průběžně rozšiřovat zejména o:

- OpenGL pipeline,
- GLFW a GLAD,
- shadery a GLSL,
- transformace a GLM,
- model/view/projection,
- návrh tříd aplikace, modelu a shader programu,
- práce s buffery, atributy a uniformy,
- render loop a životní cyklus OpenGL aplikace,
- debugging grafického programu.

## Konceptové poznámky

Obecně použitelné poznatky jsou v:

`project/notes/concepts/`

Aktuálně:
- `opengl-objekty-a-odpovednosti.md`
- `generalizovatelne-programovaci-principy.md`
- `transformace-a-composite.md`
- `uniformy-a-drawableobject.md`
- `sceny-animace-a-prepinani.md` (kompozice animačních pravidel, změna ownershipu, GLFW callback)
- `kamera-vlastnictvi-a-promitaci-retezec.md` (Scene–Camera kompozice, hodnotové kopie a přenos matic do GPU)
- `ovladani-kamery-vstupy-cas-a-orientace.md` (WASD, časování, mouse delta, yaw/pitch, oddělení GLFW od Camera)

Poznámka `transformace-a-composite.md` aktualizována 2026-10-28 o řetězce matic, lokální souřadnice a sluneční soustavu.

## Learning checkpointy

Datované checkpointy jsou v:

`project/notes/checkpoints/`

Aktuálně:
- `2026-10-09--application-a-model.md`
- `2026-10-09--vertex-layout-vbo-vao.md`
- `2026-10-11--shader.md`
- `2026-10-11--shader-program.md`
- `2026-10-11--raii-ownership-lifecycle-mezistav.md`
- `2026-10-11--funkcni-oop-render-pipeline.md`
- `2026-10-13--du02-navrh-transformaci-a-ownership.md` (teoretický návrh, bez implementace)
- `2026-10-15--du02-transformace-a-composite-implementace.md` (samostatná hierarchie transformací)
- `2026-10-15--du02-drawableobject-a-prenos-matice-do-gpu.md` (uniformy, vlastnictví a první fungující DrawableObject)
- `2026-10-27--du02-dynamicke-transformace-a-pristup-ke-stavu.md` (první animovaný strom, vlastnictví vs. pozorování, změna stavu vs. render)
- `2026-10-27--du02-animace-sceny-a-prepinani.md` (kompozice chování, více scén, index, chyby ownershipu)
- `2026-10-28--du02-slunecni-soustava-a-matice.md` (hierarchie pohybu, skládání matic, dynamické parametry, omezení DU02)
- `2026-11-05--du03-kamera-vlastnictvi-a-aktualizace-matic.md` (samostatný návrh kamery, kompozice a životnost, GLM/view/projection, rozpracované resize)
- `2026-11-09--du03-ovladani-kamery-wasd-a-mys.md` (WASD, myš, delta události, reflexe chyb, funkční uzavření základní navigace)

Checkpoint se v učitelském chatu spouští slovem:

`checkpoint`

Podrobná pravidla jsou v `project/AGENTS.md`.
