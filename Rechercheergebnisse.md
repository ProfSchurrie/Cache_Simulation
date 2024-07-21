# Rechercheergebnisse

## Cache-Größe und -Latenz

- Größen von direkt abgebildeten Caches (Finley):
  - Anzahl der Zeilen stets eine Zweierpotenz
    - n Index-Bits geben Cache-Zeile an
    - → $`2^n`$ Zustände und damit $`2^n`$ Cache-Zeilen
  - Können auch in größerem Maßstab gebaut werden und sind insbesondere für große Caches nicht viel schlechter als mengenassoziative Caches (Harris)
- Größen von voll assoziativen Caches (Finley):
  - Daten können in beliebigen Zeilen liegen
  - Aufwändige Suche nach dem Element für Ersetzung (in unserer Aufgabe: LRU)
  - Hohe Hardware-Komplexität aufgrund der Verarbeitungslogik und wegen der Ersetzung
  - Voll assoziative Caches teuer und daher meist klein

---

- Cache-Latenz: zwischen ~4 und ~50 Cycles
- Hauptspeicher-Latenz: ~100 Cycles

(Giceva)

Diese Werte sind vergleichbar zu Messdaten auf einem Apple M1 Prozessor (https://www.7-cpu.com/cpu/Apple_M1.html).

### Beispiel marktüblichen Cachings: Intel i7 4790

- 64 KB L1 Cache: 32 KB Befehls- & 32 KB Datencache
  - Für uns relevant: 32 KB Datencache
  - Typische L1 Cache Line Größe: 32 Byte
  - 32 KB/64 Byte = 500 Cache Lines bei einem direct-mapped oder voll-assoziativen Cache
- Spezifikationen unter  https://www.intel.de/content/www/de/de/products/sku/80806/intel-core-i74790-processor-8m-cache-up-to-4-00-ghz/specifications.html

## Cache-Architektur

- Übersicht über die verschiedenen Cachetypen: http://csillustrated.berkeley.edu/PDFs/handouts/cache-3-associativity-handout.pdf

### Direkt abgebildeter Cache

![direkt abgebildeter Cache](http://www.cs.emory.edu/~cheung/Courses/355/Syllabus/8-cache/SLIDES/FIGS/direct-mapped-cache-hw.png)
Quelle: http://www.cs.emory.edu/~cheung/Courses/355/Syllabus/8-cache/SLIDES/s06.html

### Voll-assoziativer Cache

![Voll-assoziativer Cache](https://i.ytimg.com/vi/uwnsMaH-iV0/maxresdefault.jpg)
Quelle: https://www.youtube.com/watch?v=uwnsMaH-iV0

## Notwendige Design-Decisions

- Implementierung eines Hauptspeichers, um verdrängte Daten wieder in den Cache zu laden
- Abstraktionsebene: hardware-nahe Implementierung mit Gattern (ggf. komplexer) vs. abstrahierte Implementierung mit Arrays/Bitvektoren (Abschätzung der benötigten HW-Gatter schwieriger).
- Aktualisierungsstrategien: Write-Through vs Write-Back -> Vorgabe von Write-Through
- Ladestrategien: Write-Allocation vs. Write-Around
- Voll-assoziativer Cache: Größe der Cachezeilen muss Zweierpotenz von 32 Bit/4 Byte sein (Zuortbarkeit der Offset-Bits)

## Mehr Ressourcen

- https://courses.cs.washington.edu/courses/cse378/09wi/lectures/lec15.pdf

## Quellen

Finley, Thomas. Cache. Mai 2000, https://www.cs.cornell.edu/~tomf/notes/cps104/cache.html.

Giceva, Jana. Data Processing on Modern Hardware - Lecture 2: Cache awareness. https://db.in.tum.de/teaching/ss23/dataprocessingonmodernhardware/MH_2.pdf. Zugegriffen 23. Juni 2024.

Harris, David Money, und Sarah L. Harris. Digital Design and Computer Architecture. 2. Aufl., Morgan Kaufmann, 2013.