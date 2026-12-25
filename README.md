# Simulation d'un Réseau Social Simplifié (ABR & Listes Chaînées)

Application console développée en **langage C** permettant de simuler la gestion des utilisateurs, des relations sociales (amitiés et abonnements) et la diffusion de publications à travers un fil d'actualité (Timeline).

---

## Architecture & Structures de Données

Le projet repose sur une architecture modulaire combinant trois structures de données fondamentales :

1. **Arbre Binaire de Recherche (`NoeudABR`)** :
   - Stocke les profils utilisateurs (`id`, `nom`).
   - Indexé par **ID utilisateur** pour garantir des opérations de recherche, d'insertion et de suppression en $O(\log n)$ en moyenne.
2. **Listes Chaînées Simples (`NoeudRelation`)** :
   - Associées à chaque nœud de l'ABR pour stocker dynamiquement les identifiants des **amis** (relation bidirectionnelle/symétrique) et des **abonnements** (relation unidirectionnelle/asymétrique).
3. **Piles LIFO (`Message`)** :
   - Chaque utilisateur possède sa propre pile de publications (*Last In, First Out*), permettant d'accéder instantanément à ses messages les plus récents.

---

## Structure du Projet

```text
ReseauSocial_ABR/
├── structures.h      # Définition des structures (ABR, Listes chaînées, Piles, Utilisateur)
├── abr.h / abr.c     # Tâche 1 : Insertion, recherche (ID & Nom), suppression et parcours infixe
├── relations.h / .c  # Tâche 2 & Bonus : Gestion des amis, abonnements et suggestions d'amis
├── messages.h / .c   # Tâche 3 : Empilement des publications et fusion chronologique (Timeline)
├── fichiers.h / .c   # Tâche 4 : Persistance binaire (utilisateurs.bin) et texte (relations.txt)
├── main.c            # Interface console interactive et boucle principale
└── README.md         # Documentation du projet