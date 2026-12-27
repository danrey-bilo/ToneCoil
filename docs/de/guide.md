[ToneCoil](../../README.md) · [English](../guide.md) · [Русский](../ru/guide.md) · [Українська](../uk/guide.md) · [Français](../fr/guide.md)

# Erste Schritte mit ToneCoil 0.9.5

Starte ToneCoil. Für die portable Windows-Version öffnest du `ToneCoil.exe`. Version 0.9.5 enthält 31 Module und 53 Presets aus fünf Sammlungen. Beim ersten Start ist **Golden Hour** geladen. Der Eingang ist stummgeschaltet, der Ausgang steht auf −12 dB.

Wähle im englischen Menü **Settings → Interface → Language → Deutsch**. Die Sprache kannst du später unter **Einstellungen → Oberfläche → Sprache** ändern. Modellnamen, Werks-Presets und die Beschriftung der Geräte bleiben im Original erhalten.

![Signalweg im Preset Thunder Riff.](../images/studio-de-board.png)

## Gitarre anschließen

1. Stelle die Lautstärke der Kopfhörer niedrig ein. Schließe Gitarre und Kopfhörer an das Audiointerface an.
2. Wähle unter **Einstellungen → Audiogerät** den Treiber, den Gitarreneingang und die Ausgänge für deine Kopfhörer. Klicke auf **Ausgang testen**.
3. Wechsle zur **Signalkette** und klicke auf **Eingang aktivieren**. Spiele einige Töne und erhöhe die Lautstärke langsam. Leuchtet **CLIP** am Eingang auf, reduziere die Eingangsverstärkung am Interface.
4. Über den Presetnamen wählst du einen anderen Sound. In der **Bibliothek** kannst du Module hinzufügen. Sichere eine eigene Version über **Speichern → Kopie speichern**.

## Regler und Mikrofone

- Ziehe einen Regler nach oben oder unten. Halte für die Feinabstimmung **Umschalt** gedrückt. Halte **Strg** beim Anfassen des Reglers gedrückt, um ihn im Kreis zu drehen. Den Bypass schaltest du direkt am Gerät ein, etwa über den Netzschalter des Verstärkers oder den Fußschalter des Pedals.
- Gib das Tempo oben im Feld **BPM** ein oder tippe mindestens zweimal im Takt auf **TAP**. Synchronisierte Effekte übernehmen dieses Tempo.
- Bei einem Combo bilden Verstärker und Lautsprecher ein einziges Modul. Ziehe die Mikrofonkapsel auf dem Gitter an die gewünschte Stelle. Ein Doppelklick auf das Mikrofon stellt die Aufnahmeposition wieder her.
- Unter **Mikrofonpegel** zeigen die Fader A und B die gespeicherte Verstärkung vor der Panoramaregelung an. Ein Doppelklick auf den Fader stellt den Profilwert wieder her. Drücke bei ausgewähltem Fader **0** für 0 dB. Bei −∞ bleibt das Mikrofon ausgewählt und ist stumm.
- Klicke auf den Zahlenwert, um den Pegel einzugeben. Komma und Punkt sind möglich. **Eingabe** bestätigt den Wert, **Esc** verwirft die Änderung.

![Mikrofonpegel A und B der Satch Green 4×12 im Preset Thunder Riff.](../images/studio-de-mixer.png)

Wenn kein Ton zu hören ist, prüfe die Eingangspegel und das gewählte Ausgangspaar. Prüfe bei einer Lautsprecherbox auch, ob mindestens ein Mikrofon eingeschaltet ist und sein Fader über −∞ steht.

## Einstellungen auf einen anderen Computer übertragen

Das Tempo gehört in der eigenständigen App zur Sitzung. Wenn du das Preset wechselst, bleibt der BPM-Wert erhalten. Die Mikrofonpegel werden für jedes Preset einzeln gespeichert.

Schließe ToneCoil und sichere beide Ordner, bevor du auf einen anderen Computer wechselst.

- Unter `%LOCALAPPDATA%/ToneCoil Offline` findest du die Bibliothek und die Spracheinstellung. Deine Presets liegen als `.tcpr`-Dateien im Unterordner `Presets/User`.
- Unter `%APPDATA%/ToneCoil Offline` liegen die Sitzung und die Audioeinstellungen. Prüfe auf dem neuen Computer die Ein- und Ausgänge.
