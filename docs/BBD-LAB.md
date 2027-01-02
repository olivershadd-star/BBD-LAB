# BBD Lab 0.0.3 bêta · Banc natif du chantier 28

Copie indépendante de MODULAR 1.16.8, révision 30403857808e9a978c060d974ca2b410a57184c4.
Sous Windows, extraire le ZIP puis lancer `Standalone/BBD Lab.exe`. Le synthé VST3
`BBD Lab.vst3` a son propre identifiant. Garder les projets et recettes de laboratoire
sous de nouveaux noms. Les fichiers de la bibliothèque utilisateur peuvent rester partagés.

## Retrouver les essais HTML

Activer le rack et placer **BBD Exciter → BBD Engine → BBD Out** dans trois emplacements
consécutifs. Régler les trois Mix à 100 % et les sorties à 0 dB. Baisser le master avant
de jouer. Dans Engine, choisir **Onde**. Maintenir une seule note, écouter quelques cycles,
puis descendre lentement la fréquence vers 3 Hz et revenir. Changer les étages par paliers.
À 0,5 Hz la ligne met deux secondes à se remplir. Attendre après un changement de longueur.

Le menu de recettes d’Engine applique Pincée, Basse, Métal, Onde, Drone, Brume ou FM.
Il règle également la source et le masque de l’Exciter placé juste avant (emplacements vides
ignorés). Les réglages de sortie et le tempo restent libres. Le menu revient à son titre
après application. Sauvegarder la chaîne pour conserver les valeurs modifiées.

- **Exciter** remplace l’entrée à Mix 100 %. Bruit décroissant, sinus amorti, impulsion de
  0,12 ms, souffle continu ou accord pincé. Boucle 1 répète à la cadence indiquée en BPM.
  Fixe 1 répète le même bruit. Masque 255 joue chaque temps, 41 joue les temps 1, 4 et 6 sur 8.
  Lier sinus 1 suit la fréquence nominale du moteur actif qui suit. À 0, régler Sinus Hz.
  Pour retrouver l’accord du banc Core, utiliser 60 BPM et 255.
- **Engine** affiche la fréquence de capture centrale et le retard nominal. La fréquence
  nominale règle l’inverse du retard. Les six paliers vont de 128 à 4 096 étages. Par défaut,
  doubler la longueur double l’horloge. Dans « … », Horloge fixe 1 compense un changement manuel
  de palier en ajustant la fréquence dans la plage 0,5–880 Hz. Durée s > 0 calcule le gain de
  retour en conservant son signe. Remettre à 0 pour reprendre le réglage manuel. Brume choisit 20 s.
- **Out** retire la composante continue, applique la saturation et le volume du prototype.
  Sculpter 0 donne la sortie brute. À 1, les coupes et les six réflexions stéréo sont actives.
  Les réflexions utilisent la somme mono des deux canaux. Le trajet direct reste stéréo.

### Repères des versions originales

| Référence | Réglages pour isoler l’étape |
|---|---|
| 0.1.0 | Boucle 0, sortie brute, retour manuel, déclenchement à la note |
| 0.1.1 | Boucle 1, masque 255, bruit fixe ou variable |
| 0.1.2 | Étudier le verrouillage de l’horloge et les fréquences basses |
| 0.1.3 | Balayage logarithmique, durée de retour, masque à huit pas, Brume |
| 0.1.4 | Activer Sculpter sur Out pour comparer les filtres et l’espace |

Les cinq versions ont le même calcul de ligne. Ces repères reproduisent les comportements
avec les commandes actuelles. La courbe de fréquence reste logarithmique pour tous les essais.
La lecture d’un fichier passe par Wave à la place de l’Exciter. Le découpage et les fondus
de Wave diffèrent du lecteur HTML. Chaque nouvelle voix repart avec sa propre ligne vide.
Pour conserver la mémoire entre les frappes, utiliser la boucle interne sur une note tenue.
Le moteur initial **BBD Core** reste disponible pour la comparaison suivante.

## Comparaison Core · matière et nettoyage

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
