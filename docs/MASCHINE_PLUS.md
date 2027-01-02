# MODULAR BBD sur la Maschine+

Un effet pour la **Maschine+** (système **2.4.0** ou plus récent). Il contient toute la chaîne de BBD Lab : la frappe,
**deux lignes BBD**, le filtre, la saturation et l'espace.

## Installer

1. Télécharge `MODULAR-BBD-MaschinePlus-Linux-x64.zip` dans la page **Releases** de BBD Lab, puis extrais-le.
2. Éteins la Maschine+ et mets sa carte SD dans l'ordinateur.
3. Sur la carte, ouvre `Native Instruments`, puis `VST`. Copie dedans le dossier **`MODULAR-BBD`**, à côté de `MODULAR`.
4. Remets la carte, rallume, puis **SETTINGS → SYSTEM → ADVANCED → Custom VSTs → RESCAN** (bouton 6).

N'enlève jamais la carte pendant qu'un son utilise un de ces plugins : la Maschine+ planterait.

## Le charger

Sur un son, **PLUG-IN**, va à droite jusqu'à l'emplacement vide (**EMPTY**), puis **SHIFT + BROWSER**, vendeur
**ANKS Labs**, **MODULAR BBD**, **bouton 8** (LOAD).

## Par où commencer

Il s'ouvre sur **Grave+rapide** : la ligne A, grave et lente, entre dans la ligne B, rapide. Envoie-lui un son et tourne :

- **Vitesse** (page 1) : accélère ou ralentit les deux lignes ensemble.
- **A Etages** ou **B Etages** : la ligne s'allonge ou se raccourcit pendant que le son passe. Elle n'est jamais vidée.
- **Entree** sur **La frappe** : plus besoin de son, l'effet tape lui-même dans la ligne, au tempo.

## Les pages

| Page | Potards |
|---|---|
| **1 Général** | Recette, Mélange, Sortie, Vitesse, Trajet, Entrée, Saturation, Espace |
| **2 Ligne A** | Mode, Hauteur, Étages, Retour, Durée, Filtre, LFO vitesse, LFO % |
| **3 Ligne B** | les mêmes |
| **4 Frappe** | Frappe, Rythme, Motif, Niveau frappe, Niveau son, Sinus, Bruit, Départ |
| **5 Filtre** | Coupe-bas, sa pente, Coupe-haut, sa pente, Creux, Creux dB, Place, Ton de l'espace |

- **Recette** : Grave+rapide, puis les sept de BBD Lab : Pincée, Basse, Métal, Onde, Drone, Brume, FM. Ces sept-là
  utilisent la ligne A seule. Une recette règle les lignes, le trajet, la frappe et son motif. Elle ne touche pas au
  reste.
- **Trajet** : A puis B, B puis A, A + B côte à côte, A seule, B seule.
- **Mode** : en **Note**, la ligne chante à la hauteur choisie et les étages changent son timbre. En **Horloge**, le
  potard Hauteur règle la vitesse de la ligne : lente, elle traîne et se déchire ; plus d'étages, plus de retard.
- **Retour** : au milieu, rien. Vers les bouts, la ligne résonne de plus en plus longtemps. Le côté négatif donne un autre
  registre.
- **Durée** : le temps que met la ligne à s'éteindre. **Manuel** laisse le Retour décider. La Durée garde le signe du
  Retour.
- **LFO** : jusqu'à 200 Hz. Au-dessus de 20 Hz environ, il ne balance plus, il salit le timbre.
- **Motif** : les pas qui frappent, sur huit. **Contre** = 2, 4, 6, 8.
- **Sinus** : sur **Suit ligne**, la frappe Sinus prend la hauteur de la ligne.
- **Départ** : **Avec PLAY**, la frappe suit la lecture. **Toujours**, elle tape aussi à l'arrêt.
- **Place** : le filtre **Après** les lignes, ou **Avant**.

## Bon à savoir

- L'effet ne reçoit pas les notes des pads : c'est le potard **Hauteur** qui accorde la ligne.
- Après 5 secondes de silence, il dort et ne coûte presque plus rien.
- Il a été testé sur ordinateur, pas encore sur une vraie Maschine+.
