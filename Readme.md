# Aufgabenstellung

Aufgrund eines zunehmenden Ungleichgewichts zwischen der Prozessorgeschwindigkeit und der Speicherbandbreite ist es heute üblich Pufferspeicher zu verwenden (McKee).
Für die Architektur der Caches gibt es verschiedene Konzepte.

Dieses Projekt analysiert die Unterschiede zwischen direkt abbildenden und voll-assoziativen Caches.
Dazu wurden zunächst im Rahmen der Literaturrecherche bisherige Erkenntnisse zusammengetragen und nachfolgend zusammengefasst.
Darüber hinaus haben wir eine Cache-Simulation mit SystemC erstellt, die auf Basis von Eingabedateien, die den Speicherzugriff simulieren, Ergebnisse wie Hits, Misses und die Anzahl der primitiven Gatter liefert.

# Literaturrecherche

Die Cache-Latenz liegt etwa zwischen 4 und 50 Cycles, während die Hauptspeicher-Latenz bei etwa 100 Cycles liegt (Giceva).

## direkt abbildender Cache

![direkt abgebildeter Cache](http://www.cs.emory.edu/~cheung/Courses/355/Syllabus/8-cache/SLIDES/FIGS/direct-mapped-cache-hw.png)

Jede Speicheradresse wird eindeutig auf eine Stelle im Cache abgebildet.

Die Anzahl der Zeilen ist bei direkt abbildenden Caches stets eine Zweierpotenz (Finley).
Diese können auch im größeren Maßstab gebaut werden und sind insbesondere für große Caches nicht viel schlechter als mengenassoziative Caches (Harris).

## voll-assoziativer Cache

![voll-assoziativer Cache](https://i.ytimg.com/vi/uwnsMaH-iV0/maxresdefault.jpg)

Jede Speicheradresse kann in jeder Stelle im Cache stehen.
Die Suche nach Elementen kann dementsprechend aufwändig sein.
Voll-assoziative Caches haben eine hohe Hardware-Komplexität, sind teuer und sind daher meistens klein.
(Finley)

# Simulation

Um die Simulation auszuführen, muss zunächst das Programm kompiliert werden.

```bash
make
```

Im Anschluss kann die Simulation ausgeführt werden. Im `examples` Ordner liegen verschiedene Dateien, die exemplarisch den Speicherzugriff bei dem BFS- und DFS-Algorithmus simulieren.

Nachfolgender Befehl simuliert den Speicherzugriff von BFS mit 150 Knoten auf einem direkt abbildenden Cache mit 2 Cache-Zeilen, die je 8 Byte groß sind. Die Cache-Latenz ist 20 Cycles, die Speicherlatenz ist 100 Cycles.

```bash
./program examples/bfs_150.csv -c 100000000 --directmapped --cacheline-size 8 --cachelines 2 --cache-latency 20 --memory-latency 100
```

# Ausblick

- Mehrere Cache-Layer: Zweite Cache-Instanz statt Memory Manager
- Simulation des Hintergrundspeichers als Erweiterung des Hauptspeichers
- n-fach assoziativer Cache als Mittelweg zwischen voll-assoziativ und direkt abbildend

# Aufgabenaufteilung

- Sören Coremans: 
  - Implementierung C-Rahmenprogramm, `CACHE`, `Cache_Unit`
  - Auswertung, Implementierung `DFS` Generator
- Sebastian Dohmen:
  - Implementierung `CACHE_LINE`, `Cache_Unit`
  - Implementierung `BFS` Generator
  - Dokumentation, Schaltkreisanalyse (Diagramm)
  - Literaturrecherche
- Benjamin Schmitz:
  - Implementierung `MEMORY`, `LRUQueue`, `CPU_UNIT`, `Makefile`, Anbindung C-Rahmenprogramm and C++-Programm
  - Präsentation, `Readme.md`, Schaltkreisanalyse (Diagramm)
  - Auswertung
  - Literaturrecherche

# Quellen

Finley, Thomas. Cache. Mai 2000, https://www.cs.cornell.edu/~tomf/notes/cps104/cache.html.

Giceva, Jana. Data Processing on Modern Hardware - Lecture 2: Cache awareness. https://db.in.tum.de/teaching/ss23/dataprocessingonmodernhardware/MH_2.pdf. Zugegriffen 23. Juni 2024.

Harris, David Money, und Sarah L. Harris. Digital Design and Computer Architecture. 2. Aufl., Morgan Kaufmann, 2013.

McKee, Sally A. „Reflections on the Memory Wall“. Proceedings of the 1st Conference on Computing Frontiers, ACM, 2004, S. 162. DOI.org (Crossref), https://doi.org/10.1145/977091.977115.

