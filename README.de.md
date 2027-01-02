<p align="center">
  <img src="docs/banner.png" width="880" alt="Irokira: shiny counter for Pokémon Ultra Sun and Ultra Moon">
</p>

<p align="center">
  <a href="https://github.com/X-Baxinator-X/irokira/releases/latest"><img src="https://img.shields.io/github/v/release/X-Baxinator-X/irokira?color=c49a1a" alt="Neueste Version"></a>
  <a href="https://github.com/X-Baxinator-X/irokira/releases"><img src="https://img.shields.io/github/downloads/X-Baxinator-X/irokira/total?color=3b4274" alt="Downloads"></a>
  <a href="https://github.com/X-Baxinator-X/irokira/actions/workflows/build.yml"><img src="https://github.com/X-Baxinator-X/irokira/actions/workflows/build.yml/badge.svg" alt="Build"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/X-Baxinator-X/irokira?color=3b4274" alt="Lizenz"></a>
</p>

<p align="center">
  <b><a href="https://github.com/X-Baxinator-X/irokira/releases/latest">⬇ Download</a> · <a href="https://github.com/X-Baxinator-X/irokira/releases">Was ist neu</a></b>
</p>

<p align="center">
  <b><a href="README.md">English</a> · Deutsch</b>
</p>

<p align="center">
  <img src="docs/screenshot.png" alt="Zähler im Spiel, Tasten-Panel auf dem Touchscreen">
</p>

**Ein Shiny-Zähler, der von selbst zählt.** Irokira ist ein 3DS-Plugin (`.3gx`) für Pokémon Ultrasonne und Ultramond. Es zählt jede wilde Begegnung und jeden SOS-Ruf für dich und zeigt Zählerstand und Shiny-Chance direkt im Spiel. Kein Cheat: Es liest nur mit und ändert weder deine Pokémon noch deinen Spielstand.

Irokira ist ein englisches Projekt mit deutscher Unterstützung: Plugin, OBS-Dateien und diese Anleitung gibt es auch auf Deutsch.

**Was es kann**

- Zählt wilde Begegnungen und SOS-Rufe selbst, Eier von Hand
- Zeigt dein Ziel-Pokémon als große Zahl, dazu alle wilden Pokémon, die SOS-Kette und die Shiny-Chance
- Erkennt den Schillerpin in deinem Beutel
- Beginnt nach jedem Shiny eine neue Phase und führt ein Archiv deiner Funde
- Zeigt Tempo und Jagdzeit, speichert nach jeder Begegnung
- Schickt die Zahlen an OBS für deinen Stream
- Deutsch und Englisch

**Unterstützte Spiele**

| Spiel | Version | Echter 3DS | Emulator Azahar |
|---|---|---|---|
| Ultrasonne | Update 1.2 | ✅ getestet | ✅ getestet |
| Ultramond | Update 1.2 | ✅ getestet | ✅ getestet |
| Ultrasonne / Ultramond | 1.0 (ohne Update) | nicht getestet | ✅ getestet |
| Ultrasonne / Ultramond | Update 1.1 | ❌ nicht unterstützt, Update 1.2 installieren | ❌ |

Was noch ungetestet ist oder nicht geht: [Bekannte Grenzen](#8-bekannte-grenzen-pläne-und-mithelfen).

**Schnellstart** (für einen gemoddeten 3DS mit Luma3DS 13+ oder Nexus3DS)

1. Kopiere [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) auf der SD-Karte nach `luma/plugins/00040000001B5000/` (Ultrasonne) oder `luma/plugins/00040000001B5100/` (Ultramond), als einzige `.3gx` dort.
2. Öffne das Rosalina-Menü (**L + Steuerkreuz runter + Select**), stelle **Plugin Loader** auf **Enabled** und wähle **Save settings**.
3. Starte das Spiel. Steht oben links „Irokira: keine Jagd (L + Start)“, läuft es. Mit **L + Start** legst du los.

Lädt bei Nexus3DS ein anderes oder gar kein Plugin: Halte beim Spielstart **Select** gedrückt und wähle `Irokira.3gx`. Neu dabei oder im Emulator? Folge der ausführlichen Anleitung unten.

**Die beiden Dateien zum Herunterladen**

| Datei | Was sie macht | Brauchst du sie? |
|---|---|---|
| [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) | Der Zähler selbst. Er läuft zusammen mit dem Spiel auf dem 3DS oder im Emulator, zählt für dich und zeigt die Zahlen auf dem Bildschirm. | Immer |
| [`receiver.py`](../../releases/latest/download/receiver.py) | Ein kleines Programm für den PC. Es empfängt die Zahlen vom Spiel und speichert sie als Textdateien, damit OBS sie in deinem Stream zeigen kann. | Nur zum Streamen mit OBS |

## Inhalt

**Zuerst, für beide**
1. [Vorbereiten](#1-vorbereiten)

**Dann eins von beiden**

2. [Auf dem 3DS einrichten](#2-auf-dem-3ds-einrichten)
3. [Im Emulator Azahar einrichten](#3-im-emulator-azahar-einrichten)

**Danach wieder für beide**

4. [Deine erste Jagd](#4-deine-erste-jagd)
5. [Bedienung](#5-bedienung)
6. [Zahlen in OBS anzeigen](#6-zahlen-in-obs-anzeigen) (nur zum Streamen)
7. [Wenn etwas nicht geht](#7-wenn-etwas-nicht-geht)
8. [Bekannte Grenzen, Pläne und Mithelfen](#8-bekannte-grenzen-pläne-und-mithelfen)

**Für Entwickler**

9. [Bauen](#9-bauen)
10. [Quellen und Lizenz](#10-quellen-und-lizenz)

## 1. Vorbereiten

Das brauchst du immer, egal ob 3DS oder Emulator:

1. **Pokémon Ultrasonne oder Ultramond, Version 1.0 (ohne Update) oder Update 1.2.** Du weißt nicht, welche du hast? Richte einfach alles ein: Irokira zeigt dein Spiel und seine Version oben unter **Select → Hilfe / Tasten**. Update 1.1 wird nicht unterstützt, installiere Update 1.2.
2. **Das Plugin:** Lade [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) herunter.

Auf dem 3DS brauchst du außerdem ein gemoddetes Gerät, wie du das prüfst, steht in Schritt 2.

Weiter geht es mit [Schritt 2 für den 3DS](#2-auf-dem-3ds-einrichten) oder [Schritt 3 für den Emulator](#3-im-emulator-azahar-einrichten).

## 2. Auf dem 3DS einrichten

**Dein 3DS muss gemoddet sein.** Ein 3DS, wie er aus dem Laden kommt, kann keine Plugins laden. Er braucht die Custom Firmware **Luma3DS ab Version 13** oder **Nexus3DS**, eine Variante von Luma3DS. Das geht auf jedem 3DS und 2DS.

**So prüfst du es:** Schalte den 3DS ein und drücke im Home-Menü **L + Steuerkreuz runter + Select**. Geht ein Menü namens „Rosalina“ auf, ist dein Gerät gemoddet und es kann weitergehen. Passiert nichts, ist es das nicht. Wie man das ändert, steht auf [3ds.hacks.guide](https://3ds.hacks.guide) (englisch).

**Außerdem brauchst du** eine Möglichkeit, die SD-Karte an den PC zu stecken, zum Beispiel einen Kartenleser.

**Ältere Modelle:** Auf Geräten ohne „New“ im Namen (3DS, 3DS XL, 2DS) geht Luma3DS mit dem Speicher für Plugins anders um. Dort ist Irokira nicht getestet. Startet das Spiel nicht, schalte den Plugin Loader wieder aus.

### Plugin kopieren

1. Schalte den 3DS aus und stecke die SD-Karte in den PC. Sie erscheint wie ein USB-Stick.
2. Lege auf der SD-Karte diese Ordner ineinander an, falls es sie noch nicht gibt. Den Ordner `luma` gibt es meist schon:

   | Spiel | Ordner |
   |---|---|
   | Ultrasonne | `luma` → `plugins` → `00040000001B5000` |
   | Ultramond | `luma` → `plugins` → `00040000001B5100` |

3. Kopiere `Irokira.3gx` in den innersten Ordner, also den mit der langen Nummer. Dort darf keine andere `.3gx`-Datei liegen, denn es läuft immer nur ein Plugin pro Spiel.
4. Stecke die SD-Karte wieder in den 3DS und schalte ihn ein.

### Plugin-Loader einschalten

1. Drücke **L + Steuerkreuz runter + Select**. Das Rosalina-Menü geht auf.
2. Stelle **Plugin Loader** auf **Enabled**.
3. Wähle im selben Menü **Save settings**, sonst ist er nach einem Neustart wieder aus.
4. Schließe das Menü mit **B** und starte das Spiel.

### Aktualisieren und entfernen

- **Aktualisieren:** Ersetze die alte `Irokira.3gx` auf der SD-Karte. Deine Jagden bleiben erhalten.
- **Kurz ausschalten:** Stelle den Plugin Loader im Rosalina-Menü auf **Disabled**.
- **Entfernen:** Lösche `Irokira.3gx`.

Weiter mit [Schritt 4: Deine erste Jagd](#4-deine-erste-jagd).

## 3. Im Emulator Azahar einrichten

Dieser Teil ist für sich allein vollständig, den 3DS-Teil musst du dafür nicht lesen. Azahar ist ein Programm, das 3DS-Spiele am PC ausführt. Getestet ist alles mit Azahar 2127.1.1.

### Spiel und Update installieren

Läuft Ultrasonne oder Ultramond schon in Azahar, überspringst du das.

1. Wähle in Azahar **Datei → CIA installieren...** und dann die Datei deines Spiels.
2. Hast du das Update 1.2, installierst du es genauso. Der Zähler läuft auch ohne Update.
3. Meldet Azahar, dass die Datei verschlüsselt ist, kann es sie nicht benutzen. In der Meldung steht ein Link mit einer Erklärung der Azahar-Entwickler.
4. Starte das Spiel einmal und schau, ob es läuft.

### Plugin kopieren

Ein Plugin ist ein kleines Zusatzprogramm, das zusammen mit dem Spiel läuft. Azahar sucht es auf seiner „SD-Karte“. Das ist einfach ein Ordner auf deinem PC.

1. Lade [`Irokira.3gx`](../../releases/latest/download/Irokira.3gx) herunter.
2. Beende das Spiel. Wähle in Azahar **Datei → Öffne den Azahar-Ordner → SDMC Ordner**. Ein Ordner geht auf, das ist die SD-Karte des Emulators.
3. Lege darin diese Ordner ineinander an, falls es sie noch nicht gibt:

   | Spiel | Ordner |
   |---|---|
   | Ultrasonne | `luma` → `plugins` → `00040000001B5000` |
   | Ultramond | `luma` → `plugins` → `00040000001B5100` |

4. Kopiere `Irokira.3gx` in den innersten Ordner, also den mit der langen Nummer. Dort darf keine andere `.3gx`-Datei liegen.

### Plugin-Loader einschalten

Azahar lädt Plugins nur, wenn du es einmal erlaubst:

1. Wähle **Emulation → Konfigurieren...** und öffne **System**.
2. Hake **3GX-Plugin-Loader aktivieren** an und bestätige mit **OK**.
3. Starte das Spiel und lade deinen Spielstand.

Beim Start erscheint auf dem oberen Bildschirm unten rechts kurz „Irokira geladen“ und oben links „Irokira: keine Jagd (L + Start)“. Dann läuft das Plugin.

**Steht dort alles auf Englisch** („Irokira: no hunt“)? Das ist normal, solange Azahar auf Englisch eingestellt ist. So wird es deutsch:

1. Lade deinen Spielstand und drücke **Select** (Taste N).
2. Gehe mit dem Steuerkreuz (Taste G) nach unten zu **Sprache / Language** und bestätige mit **A**.
3. Starte das Spiel neu, dann ist auch das Menü deutsch.

### Welche Tasten du drückst

Diese Anleitung nennt die Tasten so, wie sie auf dem 3DS heißen. Mit der Standardbelegung von Azahar sind das auf der Tastatur:

| 3DS | Tastatur | Was es im Plugin macht |
|---|---|---|
| L + Start | Q + M | Tasten-Panel öffnen |
| L + Runter | Q + G | Anzeige wechseln: flache Leiste, große Zahl, aus |
| L + Hoch | Q + T | Pause / weiter |
| L + Rechts | Q + H | +1 |
| L + Links | Q + F | −1 |
| Select | N | Plugin-Menü |
| A / B | A / S | bestätigen / zurück im Plugin-Menü |
| Steuerkreuz | T, G, F, H | im Plugin-Menü hoch, runter, links, rechts |
| L + R + Start | Q + W + M | Soft-Reset des Spiels |

Mit „Hoch“, „Runter“, „Links“ und „Rechts“ ist das Steuerkreuz gemeint, nicht das Schiebepad, mit dem du läufst. Halte Q gedrückt und drücke dann die andere Taste. Der Touchscreen ist der untere Bildschirm, tippen heißt dort mit der Maus klicken. Benutzt du einen Controller oder hast du die Tasten geändert, findest du sie unter **Emulation → Konfigurieren... → Steuerung**.

### Aktualisieren und entfernen

- **Aktualisieren:** Beende das Spiel, ersetze die alte `Irokira.3gx` durch die neue und starte das Spiel normal. Benutze beim ersten Mal nicht **Emulation → Spielstand laden**, denn in diesen Speicherständen von Azahar steckt noch das alte Plugin. Der normale Spielstand im Spiel ist in Ordnung. Deine Jagden bleiben erhalten.
- **Kurz ausschalten:** Nimm den Haken bei **3GX-Plugin-Loader aktivieren** weg.
- **Entfernen:** Lösche `Irokira.3gx`.

Weiter mit [Schritt 4: Deine erste Jagd](#4-deine-erste-jagd).

## 4. Deine erste Jagd

Ab hier ist auf dem 3DS und im Emulator alles gleich. Welche Tasten das im Emulator sind, zeigt [diese Tabelle](#welche-tasten-du-drückst).

**Vorab:** Steht beim Start des Spiels oben links „keine Jagd (L + Start)“, läuft das Plugin. Im Plugin-Menü bewegst du dich mit dem **Steuerkreuz**, bestätigst mit **A** und gehst mit **B** zurück. Lade zuerst deinen Spielstand.

![1: Tasten-Panel, 2: Liste der Jagden, 3: Name eingeben, 4: Art der Jagd](docs/hunt-de.png)

Die Nummern im Bild passen zu den Schritten:

1. Drücke im Spiel **L + Start**. Auf dem Touchscreen erscheint das Tasten-Panel.
2. Tippe im Panel auf **Jagden** und dann auf **+ Neue Jagd**.
3. Tippe auf dem Touchscreen den Namen des Pokémon ein, zum Beispiel `Iscalar`, und dann rechts auf **⏎**. Damit ist es automatisch dein Ziel. Umlaute schreibst du als ae, oe, ue, und englische Namen gehen auch.
4. Tippe auf die Art der Jagd:

   | Art | Wofür | Was zählt |
   |---|---|---|
   | Wilde Begegnungen | Gras, Höhle, Surfen | dein Ziel als große Zahl, alle wilden Pokémon daneben |
   | SOS-Kette | herbeigerufene Pokémon | genauso, mit besseren Chancen bei langer Kette |
   | Soft-Reset | feste Begegnungen, Legendäre | nur das Ziel |
   | Eier (Masuda) | Zucht | nur von Hand mit **L + Rechts** |

Unten rechts steht kurz „Neue Jagd: Iscalar (Ziel erkannt)“.

- **Name unbekannt?** Das Plugin fragt vorher nach. Mit „Namen ändern“ verbesserst du einen Tippfehler.
- **Später ändern:** Drücke **Select**. „Jagd umbenennen“ ändert den Namen und kann auch gleich das Ziel setzen. „Ziel-Pokémon wählen“ ändert nur das Ziel.

Fertig. Ab jetzt zählt das Plugin mit und speichert nach jeder Begegnung. Trainerkämpfe zählen nicht. Den Schillerpin erkennt es selbst in deinem Beutel. In einer SOS-Kette gilt die angezeigte Chance für den nächsten Helfer.

**Du hast schon vorher gezählt?** Drücke **Select** und trage deinen Stand unter „Zählerstand setzen“ ein.

**Andere Sprache?** Das Plugin ist auf einem deutschen Gerät deutsch, sonst englisch. Umstellen kannst du es mit **Select** unter „Sprache / Language“. Das Menü wechselt beim nächsten Spielstart.

## 5. Bedienung

| Tasten | Funktion |
|---|---|
| **L + Start** | Tasten-Panel mit Tempo und Jagdzeit |
| **L + Runter** | Anzeige wechseln: flache Leiste, große Zahl, aus |
| **L + Hoch** | Pause / weiter |
| **L + Rechts** | +1 von Hand |
| **L + Links** | −1, nimmt die letzte Begegnung zurück. Ein Shiny-Fund bleibt, „Shiny-Fund zurücksetzen“ im Menü entfernt das Gold |
| **Select** | Menü mit allen Optionen |

Zwischen diesen drei Anzeigen wechselst du mit **L + Runter**: große Zahl, flache Leiste, aus.

![Große Zahl, flache Leiste und keine Anzeige im Kampf](docs/counter-de.png)

So liest du die Anzeige:

| Teil | Bedeutung |
|---|---|
| `38` | Begegnungen mit deinem Ziel, nach einem Shiny golden, genau wie der rote Rand der flachen Leiste |
| `Kette 11` | SOS-Kette, bisher 11 Helfer (bei SOS-Jagden steht sie in der flachen Leiste statt des Namens) |
| `1/586` | Shiny-Chance der nächsten Begegnung |
| `Alle 131` | alle wilden Pokémon zusammen |
| `Phase 2: 19` | zweite Phase, 19 Begegnungen seit dem letzten Shiny |
| `Pause` | Zählen ist pausiert |
| Strich unten | wie wahrscheinlich ein Shiny bis jetzt gewesen wäre, voll heißt fast sicher |

Ist die Anzeige im Weg, verschiebst du sie mit **Select** unter „Anzeige-Ecke wählen“ in eine andere Ecke.

Das Menü und ein Shiny im Archiv („Gefundene Shinys“):

![Plugin-Menü und ein Eintrag im Archiv](docs/menu-de.png)

Das Spiel selbst bekommt die L-Kürzel nicht mit. **L + R + Start** ist weiter der normale Soft-Reset.

### Ziel, Phasen und Tempo

- **Ziel-Pokémon:** Heißt eine neue Jagd wie ein Pokémon, ist es das Ziel. Ändern im Menü unter „Ziel-Pokémon wählen“ (Umlaute als ae, oe, ue; englische Namen gehen auch).
- **Zählung:** Die große Zahl sagt, wie oft du dein Ziel getroffen hast. „Alle“ daneben ist die Zahl aller wilden Pokémon, denn jedes davon kann shiny sein. Beim Soft-Reset zählt nur das Ziel. Ohne Ziel zählt die große Zahl jedes Pokémon.
- **Phasen:** Jedes Shiny beginnt eine neue Phase, die Jagd läuft weiter.
- **Archiv:** Jedes Shiny steht mit Datum, Anzahl und Jagdzeit im Menü unter „Gefundene Shinys“ und in `finds.txt`.
- **Schillerpin:** Wird im Beutel erkannt.
- **Wo die angezeigte Chance nicht stimmt:** Gewöhnliche Pokémon in Ultrapforten haben [eigene Chancen bis 36 %](https://www.smogon.com/ingame/guides/ultra_space_guide), das Plugin zeigt trotzdem die normale. Bei Legendären und Ultrabestien dort stimmt die Anzeige. Bei Geschenk-Pokémon hilft der Schillerpin sehr wahrscheinlich nicht, es bleibt also bei 1/4096.
- **Tempo:** Begegnungen pro Stunde und Jagdzeit. Lücken über 10 Minuten gelten als Pause.

**Findest du ein Shiny**, wird es im Archiv eingetragen, und eine neue Phase beginnt. Die Liste steht im Menü unter „Gefundene Shinys“. Ist es dein Ziel, wird die Zahl golden. **Ohne Spoiler:** Anzeige und OBS ändern sich erst, wenn die Funkel-Animation beginnt, spätestens nach dem Kampf. Einen Alarm gibt es nicht, also schau hin, bevor du flüchtest oder neu startest.

Alle Daten liegen auf der SD-Karte in `luma/plugins/Irokira/`, im Emulator im Ordner `sdmc`. Kopiere den Ordner ab und zu woandershin, dann hast du eine Sicherung. Lösche ihn nur, wenn du deine Zählerstände loswerden willst.

**Kommst du von Version 1.4 oder älter?** Version 1.5 speichert die Jagden in `hunts.ini` statt in `hunts.txt` und übernimmt sie beim ersten Start von selbst. `hunts.txt` bleibt unverändert liegen, eine ältere Version findet deine Jagden also weiterhin, so wie sie vor dem Update waren.

## 6. Zahlen in OBS anzeigen

Das Plugin schickt seine Zahlen an ein kleines Programm auf deinem PC, den Empfänger. Der schreibt jede Zahl in eine eigene Textdatei, und OBS zeigt diese Dateien an. Du richtest drei Dinge ein, in dieser Reihenfolge:

| Teil | Wo | Was du dort machst |
|---|---|---|
| **A** | am PC | den Empfänger `receiver.py` starten |
| **B** | im Spiel, auf dem 3DS oder im Emulator | das Senden einschalten |
| **C** | in OBS, am PC | auswählen, welche Zahlen du zeigst und wie sie aussehen |

Für Teil A und B musst du nichts in OBS machen, für Teil C nichts im Spiel. Das Spielbild wird dabei nicht übertragen, nur die Zahlen.

### Teil A: am PC (einmalig)

1. Installiere [Python](https://www.python.org/downloads/), Version 3.10 oder neuer.
2. Lege einen neuen Ordner an, den du leicht wiederfindest, zum Beispiel `Dokumente\Irokira`. Lade [`receiver.py`](../../releases/latest/download/receiver.py) herunter und lege die Datei dort hinein. **In diesem Ordner erscheinen später die Textdateien für OBS.**
3. Starte sie per Doppelklick. Ein Fenster mit Text geht auf. Öffnet sich die Datei stattdessen in einem Editor, oder fragt Windows, mit welcher App, klicke sie mit der rechten Maustaste an und wähle **Öffnen mit → Python**. Unter Linux und macOS: `python3 receiver.py`.
4. Fragt die Windows-Firewall nach, erlaube den Zugriff für **private Netzwerke**.
5. Lass das Fenster offen. Es zeigt auch „Adresse für das Plugin“, zum Beispiel `192.168.178.20`. Die brauchst du nur, falls später nichts ankommt.

### Teil B: im Spiel, auf dem 3DS oder im Emulator (einmalig)

Das machst du alles im Plugin-Menü, während das Spiel läuft, nicht in OBS.

![PC-Adresse eingeben (nur falls nötig), dann „An OBS senden“ mit Haken](docs/obs-de.png)

1. **3DS:** Er muss im selben Heimnetz sein wie der PC. **Emulator:** Der Empfänger muss auf demselben PC laufen.
2. Drücke **Select**, wähle **An OBS senden** und drücke **A**. Ein Haken erscheint.
3. Schließe das Menü mit **B**. Es erscheint „OBS: ab dem naechsten Spielstart aktiv“. Starte das Spiel neu, zum Beispiel mit **L + R + Start**.
4. Lade nach dem Neustart deinen Spielstand. Es erscheint „OBS: sendet“. Diese Meldung kommt nur beim ersten Mal, damit sie später nicht stört.

Im Spiel bist du damit fertig. Eine Adresse musst du nicht eintragen: Der 3DS schickt die Zahlen an alle Geräte in deinem Heimnetz, der Emulator an den eigenen PC, und der Empfänger fängt sie auf.

**Kommt nichts an?** Manche Router blockieren das, zum Beispiel im Gäste-WLAN. Dann trägst du die Adresse aus Teil A ein: **Select → PC-Adresse für OBS**, die vier Zahlen nacheinander, nach jeder **⏎**. Eine `0` als erste Zahl stellt wieder auf automatisch.

### Wo liegen die Textdateien?

Am PC, in dem Ordner, in den du `receiver.py` gelegt hast. Sobald die ersten Zahlen ankommen, erscheint dort ein neuer Ordner `werte` mit allen Textdateien:

```
Dokumente\Irokira
├── receiver.py
└── werte
    ├── begegnungen-gesamt.txt
    ├── begegnungen-ziel-pokemon.txt
    ├── jagd-name.txt
    └── ...
```

- **Du findest den Ordner nicht?** Das Fenster von `receiver.py` zeigt seinen Pfad hinter „Dateien für OBS“ an.
- **Es gibt keinen Ordner `werte`?** Dann sind noch keine Zahlen angekommen. Prüfe Teil B oder schau unter [Wenn etwas nicht geht](#7-wenn-etwas-nicht-geht).
- **Beim englischen Plugin** heißt der Ordner `values`, und die Dateien haben englische Namen.

### Teil C: in OBS, am PC (einmalig)

Das machst du alles im Programm OBS. Der 3DS oder der Emulator läuft einfach weiter.

1. Klicke bei „Quellen“ auf **+** und wähle **Text (GDI+)**, unter Linux und macOS **Text (FreeType 2)**.
2. Hake **Aus Datei lesen** an, klicke auf **Durchsuchen** und gehe in den Ordner `werte` ([wo ist der?](#wo-liegen-die-textdateien)). Wähle eine Datei, zum Beispiel `begegnungen-gesamt.txt`.
3. Stelle Schrift, Farbe und Größe ein und zieh den Text an seinen Platz.
4. Wiederhole das für jeden Wert, den du zeigen willst.

Diese Dateien liegen im Ordner `werte`:

<details>
<summary>Alle 13 Dateien zeigen</summary>

| Datei | Inhalt | Beispiel |
|---|---|---|
| `jagd-name.txt` | Name der Jagd | Viridium |
| `begegnungen-gesamt.txt` | alle Begegnungen | 405 |
| `begegnungen-ziel-pokemon.txt` | nur das Ziel-Pokémon | 38 |
| `phase-nummer.txt` | Phase | 2 |
| `begegnungen-seit-letztem-shiny.txt` | Begegnungen seit dem letzten Shiny | 20 |
| `shiny-chance.txt` | Chance pro Begegnung | 1/1366 |
| `wahrscheinlichkeit-bis-jetzt.txt` | Wahrscheinlichkeit bis hierhin | 1,5 % |
| `begegnungen-pro-stunde.txt` | Begegnungen pro Stunde | 62 |
| `jagdzeit.txt` | Jagdzeit (Stunden:Minuten) | 6:30 |
| `sos-kette.txt` | SOS-Kette | 31 |
| `pause-status.txt` | „Pause“ oder leer | |
| `letztes-shiny-pokemon.txt` | letzter Fund dieser Jagd | Viridium |
| `alles-in-einer-zeile.txt` | das Wichtigste in einer Zeile | Viridium  405  1/1366 |

</details>

### Bei jedem Stream

Ist alles eingerichtet, bleibt nur noch das:

1. **PC:** `receiver.py` starten und das Fenster offen lassen.
2. **3DS oder Emulator:** Spiel starten und Spielstand laden. „An OBS senden“ ist noch eingeschaltet.
3. **OBS:** Nichts zu tun, die Zahlen ändern sich von selbst.

**Solange das Senden an ist, geht im Spiel kein Funk mit anderen Spielern.** Zum Tauschen oder Kämpfen schalte es aus und starte das Spiel neu.

## 7. Wenn etwas nicht geht

### Häufige Fragen

- **Ändert es meinen Spielstand?** Nein. Es liest nur mit, was das Spiel zeigt, und schreibt eigene Dateien nach `luma/plugins/Irokira/`.
- **Geht es zusammen mit einem anderen Plugin?** Nein. Pro Spiel läuft nur ein Plugin, deshalb muss `Irokira.3gx` die einzige `.3gx` im Ordner des Spiels sein.
- **Kann ich noch mit anderen tauschen und kämpfen?** Ja, solange „An OBS senden“ aus ist.
- **Welche Spielversion habe ich?** Irokira zeigt sie oben unter **Select → Hilfe / Tasten**.

### Auf beiden

| Problem | Lösung |
|---|---|
| Beim Spielstart passiert nichts | Plugin-Loader an? Datei im richtigen Ordner? Nur eine `.3gx` darin? |
| „Spielversion unbekannt“ | Der Zähler braucht Version 1.0 (ohne Update) oder Update 1.2. Mit Update 1.1 installiere das Update 1.2. Klappt es, zeigt **Select → Hilfe / Tasten** die Version |
| Die Zahl ist nicht zu sehen | Erst den Spielstand laden, dann **L + Runter** drücken |
| Es wird nichts gezählt | Steht „Pause“ da? **L + Hoch** drücken. Beim Soft-Reset zählt nur das Ziel, prüfe es unter „Ziel-Pokémon wählen“. |
| „Speichern fehlgeschlagen“ | Schalte das Gerät aus und prüfe den Sperrschieber der SD-Karte und den freien Platz. Bis dahin gehen neue Zählungen beim Beenden des Spiels verloren |
| Ein Pokémon zu viel oder zu wenig | **L + Links** oder **L + Rechts** |
| „hunts.ini nicht lesbar“ | Spiel neu starten. Bleibt es so, prüfe die SD-Karte. Das Plugin überschreibt die Datei in diesem Zustand nicht |
| „OBS: ab dem naechsten Spielstart aktiv“ | Spiel einmal neu starten |
| „OBS: sendet“, aber am PC kommt nichts an | Firewall erlaubt? Wenn ja, trag die PC-Adresse von Hand ein, siehe [Teil B](#teil-b-im-spiel-auf-dem-3ds-oder-im-emulator-einmalig). Hast du eine eingetragen: Stimmt sie noch? |
| Ich finde die Textdateien für OBS nicht | Sie liegen im Ordner `werte` neben `receiver.py`, siehe [Wo liegen die Textdateien?](#wo-liegen-die-textdateien) |
| „Port 5005 ist belegt“ | Das Programm läuft schon in einem anderen Fenster |
| Das Fenster von `receiver.py` geht sofort wieder zu | Python fehlt oder ist zu alt. Installiere es, siehe [Teil A](#teil-a-am-pc-einmalig) |

### Nur auf dem 3DS

| Problem | Lösung |
|---|---|
| Das Plugin lädt unter Nexus3DS nicht, oder ein anderes lädt | Nexus3DS merkt sich für jedes Spiel das gewählte Plugin. Halte beim Spielstart **Select** gedrückt und wähle `Irokira.3gx` |
| Der Plugin Loader ist nach jedem Neustart aus | Im Rosalina-Menü **Save settings** wählen |
| „OBS: kein Netzwerk“ | WLAN eingeschaltet? Verbindung in den Systemeinstellungen testen |
| „OBS: sendet“, aber am PC kommt nichts an | 3DS und PC im selben Netz? Nicht im Gast-WLAN? |

### Nur im Emulator

| Problem | Lösung |
|---|---|
| Nach einem Update läuft noch die alte Version | Keinen Savestate laden, sondern normal vom Spielstand starten |
| Das Plugin ist englisch | Der Emulator steht auf Englisch. Mit **Select** unter „Sprache / Language“ umstellen |

Hilft das nicht, schau in `luma/plugins/Irokira/log.txt`. Dort steht auf Englisch, wie weit das Plugin beim letzten Start gekommen ist.

**Klappt es immer noch nicht, oder hast du einen Fehler gefunden?** Schreib ein [Issue](../../issues) und hänge `log.txt` an. Nenne dabei bitte dein Gerät oder den Emulator, das Spiel und die Version von Irokira. Deutsch und Englisch sind beide in Ordnung.

## 8. Bekannte Grenzen, Pläne und Mithelfen

**Bekannte Grenzen**

- Die Shiny-Animation wurde nur im Emulator getestet.
- SOS-Ketten wurden im Spiel bis 11 Helfer getestet, längere nur mit automatischen Tests.
- Nicht getestet auf Geräten ohne „New“ im Namen (3DS, 3DS XL, 2DS).
- Gewöhnliche Pokémon in Ultrapforten zeigen die normale Chance, nicht ihre echte, viel höhere.
- Solange „An OBS senden“ an ist, kann sich das Spiel nicht mit anderen Spielern verbinden.

**Geplant**

- Eier automatisch zählen
- Die richtige Chance in Ultrapforten
- Weitere Spiele: Sonne und Mond, X und Y, Omega Rubin und Alpha Saphir

**Du kannst helfen:** Melde Fehler mit `log.txt` in einem [Issue](../../issues). Besonders willkommen sind Tests auf einem 3DS ohne „New“ und Berichte von SOS-Ketten über 11 Helfer.

## 9. Bauen

<details>
<summary>Zeigen, wie man es baut</summary>

Jeder Push wird von [GitHub Actions](../../actions/workflows/build.yml) gebaut und getestet. Die fertige `Irokira.3gx` jedes Laufs steht dort unter „Artifacts“, und Releases verwenden genau diese Datei, nachdem sie den Test im Emulator bestanden hat.

Zum Selberbauen brauchst du [devkitPro](https://devkitpro.org/wiki/Getting_Started) mit der Paketgruppe `3ds-dev`, dazu git, cmake, einen C++-Compiler für den PC und Python 3. Getestet mit devkitARM r68 und libctru 2.7.1.

1. CTRPluginFramework und 3gxtool in den getesteten Versionen direkt aus dem Quellcode bauen und installieren:

   ```
   tools/setup-ctrpf.sh
   ```

2. Das Plugin im Projektordner bauen, unter Windows in der MSYS2-Shell von devkitPro:

   ```
   ./build.sh
   ```

   Das Ergebnis ist `irokira-release.3gx`. Die Versionsnummer steht nur in `irokira.plgInfo`.

3. Tests am PC: `tools/test.sh`
4. Tests im Emulator Azahar: siehe [tools/azahar](tools/azahar/README.md) (englisch).

</details>

## 10. Quellen und Lizenz

Copyright (C) 2026 X-Baxinator-X. Dieses Projekt steht unter der [GNU General Public License v3.0](LICENSE). Du darfst es benutzen, ändern und weitergeben. Gibst du es weiter, muss der Quellcode unter derselben Lizenz dabei sein.

| Projekt | Wofür | Lizenz |
|---|---|---|
| [pkm-rs](https://github.com/zaksabeast/pkm-rs) | PK7-Entschlüsselung und Testdaten | GPL-3.0 |
| [PokeReader](https://github.com/zaksabeast/PokeReader) | Speicheradressen | GPL-3.0 |
| [PKHeX](https://github.com/kwsch/PKHeX) | Listen der Pokémon-Namen | GPL-3.0 |
| [3DSShinyHunter](https://github.com/SirSnorealot/3DSShinyHunter) | Adresse des SOS-Helfers | GPL-2.0 |
| [AlolanCTRPluginFramework](https://github.com/biometrix76/AlolanCTRPluginFramework) | Adresse des Kampf-Zustands | GPL-3.0 |
| [CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework) | Plugin-Gerüst, Teil der `.3gx` | eigene Lizenz, siehe dort `LICENSE.txt` |
| [libctru](https://github.com/devkitPro/libctru) | 3DS-Bibliothek, Teil der `.3gx` | zlib |

Der Name verbindet die japanischen Wörter *iro* (Farbe) und *kira* (funkeln), genau wie bei einem Shiny. Das Plugin ist mit Hilfe von Claude Code entstanden.

Das ist ein inoffizielles Fanprojekt. Es steht in keiner Verbindung zu Nintendo, Game Freak, Creatures oder The Pokémon Company. Pokémon und die Namen der Pokémon sind Marken ihrer Inhaber. Das Projekt enthält keine Spieldateien. Benutzung auf eigene Gefahr.

[Nach oben](#readme)
