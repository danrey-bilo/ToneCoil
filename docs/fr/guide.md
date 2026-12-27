[ToneCoil](../../README.md) · [English](../guide.md) · [Русский](../ru/guide.md) · [Українська](../uk/guide.md) · [Deutsch](../de/guide.md)

# Premiers pas avec ToneCoil 0.9.5

Lancez ToneCoil. Pour la version portable sous Windows, ouvrez `ToneCoil.exe`. La version 0.9.5 contient 31 modules et 53 presets répartis en cinq collections. Au premier lancement, **Golden Hour** est chargé. L’entrée est coupée et la sortie est réglée sur −12 dB.

Dans le menu anglais, sélectionnez **Settings → Interface → Language → Français**. Vous pourrez ensuite changer la langue dans **Réglages → Interface → Langue**. Les modèles, les presets d’usine et les inscriptions sur les appareils conservent leurs noms d’origine.

![Chaîne du signal dans le préréglage Thunder Riff.](../images/studio-fr-board.png)

## Brancher la guitare

1. Baissez le volume du casque. Branchez la guitare et le casque sur l’interface audio.
2. Dans **Réglages → Périphérique audio**, choisissez le pilote, l’entrée de la guitare et les sorties du casque. Cliquez sur **Tester la sortie**.
3. Revenez dans **Chaîne du signal** et cliquez sur **Activer l’entrée**. Jouez quelques notes et augmentez progressivement le volume. Si le voyant **CLIP** s’allume à l’entrée, réduisez le gain de l’interface.
4. Cliquez sur le nom du preset pour changer de son. La **Bibliothèque** permet d’ajouter des modules. Pour garder votre version, choisissez **Enregistrer → Enregistrer une copie**.

## Commandes et micros

- Faites glisser un bouton vers le haut ou vers le bas. Maintenez **Maj** pour affiner le réglage. Maintenez **Ctrl** avant de saisir le bord du bouton pour le tourner en cercle. Utilisez l’interrupteur de l’ampli ou appuyez sur la pédale pour désactiver le module.
- Saisissez le tempo dans le champ **BPM** en haut de la fenêtre ou cliquez au moins deux fois sur **TAP** en rythme. Les effets synchronisés suivent ce tempo.
- Dans un combo, l’ampli et les haut-parleurs forment un seul module. Déplacez la capsule du micro sur la grille. Un double-clic sur le micro le ramène à sa position d’enregistrement.
- Dans **Niveaux des micros**, les faders A et B indiquent le gain enregistré pour chaque micro avant panoramique. Double-cliquez sur un fader pour rétablir le gain du profil. Sélectionnez le fader et appuyez sur **0** pour régler le gain à 0 dB. À −∞, le micro reste sélectionné et son signal est coupé.
- Cliquez sur la valeur numérique pour la modifier. Le point et la virgule sont acceptés. **Entrée** valide la saisie et **Échap** l’annule.

![Niveaux des micros A et B du baffle Satch Green 4×12 dans Thunder Riff.](../images/studio-fr-mixer.png)

Si vous n’entendez rien, vérifiez le niveau d’entrée et la paire de sorties sélectionnée. Sur un baffle, assurez-vous qu’au moins un micro est actif et que son fader est au-dessus de −∞.

## Transférer ses réglages sur un autre ordinateur

Dans l’application autonome, le tempo est enregistré avec la session. Quand vous changez de preset, la valeur en BPM reste la même. Les niveaux des micros sont enregistrés séparément dans chaque preset.

Fermez ToneCoil et sauvegardez les deux dossiers avant de changer d’ordinateur.

- Le dossier `%LOCALAPPDATA%/ToneCoil Offline` contient la bibliothèque et le choix de la langue. Vos fichiers `.tcpr` se trouvent dans le sous-dossier `Presets/User`.
- Le dossier `%APPDATA%/ToneCoil Offline` contient la session et les réglages audio. Vérifiez les entrées et les sorties sur le nouvel ordinateur.
