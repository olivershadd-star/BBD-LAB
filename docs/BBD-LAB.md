# BBD Lab 0.0.1 bêta · Banc natif du chantier 28

Copie indépendante de MODULAR 1.16.8, révision 30403857808e9a978c060d974ca2b410a57184c4.
Sous Windows, extraire le ZIP puis lancer `Standalone/BBD Lab.exe`. Le synthé VST3
`BBD Lab.vst3` a son propre identifiant. Garder les projets et recettes de laboratoire
sous de nouveaux noms. Les fichiers de la bibliothèque utilisateur peuvent rester partagés.

## Premier patch · matière et nettoyage

Commencer à faible volume. Charger une boucle dans **Wave** en source du synthé.
Les pistes d'accompagnement mélangées au master ne traversent pas le rack de la voix.
Activer le rack et placer dans l'ordre suivant, avec les modules concernés allumés.

1. **BBD Core** · 1 024 étages, horloge 3,2 kHz, LFO 0,27 Hz, profondeur 48 %, retour 0.
2. **BBD Core** · 1 024 étages, horloge 24 kHz, LFO 6,4 Hz, profondeur 22 %, retour 0.
3. **Filter Lab** · coupe-bas 80 Hz, coupe-haut 4 500 Hz, pentes 2 et 2, creux 0 dB.
4. **Filtre** en mode **EQ 4 bandes** · commencer à plat. Chercher une fréquence gênante
   en déplaçant une bande réglée à −6 dB, Q 4. Comparer avec le bypass à volume voisin.

Le Mix à 100 % isole le son traité. Inverser les deux BBD dans la chaîne puis déplacer le filtre
avant la première. Enregistrer chaque variante comme recette de chaîne distincte. Pour les textures,
intercaler Granulaire entre les deux BBD et tester aussi après les deux. Avec une seule ligne,
essayer 2 048 étages, 32,768 kHz, LFO 0,13 Hz à 3 %, retour +0,9893 et filtre de retour 2 400 Hz.
C'est un point de départ inspiré de Brume. Le circuit et le niveau diffèrent du prototype.

## Lire les commandes

Chaque instance possède deux files stéréo indépendantes gauche/droite et une horloge commune.
La fréquence de capture varie de 1 à 200 kHz au centre, avec modulation sinusoïdale jusqu'à ±85 %.
Les macros du rack peuvent piloter les réglages. Pour une automation externe seule, réduire
la profondeur du LFO à zéro. Le changement de longueur vide la mémoire de la ligne.
Le retard nominal en millisecondes vaut le nombre d'étages divisé par deux fois l'horloge en kHz.
Le retour signé réinjecte la sortie maintenue après un passe-bas interne et une limitation douce
de l'entrée de la ligne. À zéro, le transport est seul et Retour Hz reste sans effet.
La mémoire est propre à chaque voix. Son extinction dépend aussi de la durée de vie de la voix.
Les fréquences basses de capture peuvent produire du repliement spectral.

Filter Lab combine deux coupes Butterworth indépendantes et un creux de Q 2.
Les pentes 1, 2, 3 et 4 correspondent à 12, 24, 36 et 48 dB/octave.
Un creux de 0 dB est neutre. Les deux coupes restent actives. Si le passe-haut dépasse le
passe-bas, le signal peut presque disparaître. Pour comparer le signal d'origine, désactiver le module.

## Fiche d'écoute

Conserver la recette, le WAV source et sa position, le tempo, la note, le nombre de voix,
la fréquence hôte et le niveau. Décrire séparément le changement des attaques, l'énergie
entre deux frappes, les bandes à atténuer et la préférence musicale.
