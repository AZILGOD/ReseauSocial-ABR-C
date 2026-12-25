#ifndef FICHIERS_H
#define FICHIERS_H

#include "structures.h"
#include "abr.h"
#include "relations.h"

// Sauvegarde l'ABR (préfixe) dans utilisateurs.bin et les listes dans relations.txt
void sauvegarderDonnees(NoeudABR* racine, const char* fichierUsers, const char* fichierRel);

// Charge utilisateurs.bin puis relations.txt et retourne la racine de l'ABR reconstruit
NoeudABR* chargerDonnees(const char* fichierUsers, const char* fichierRel);

#endif