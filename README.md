# GESTION-ETUDIANTS

Un système de gestion d'étudiants développé en C par Yassin & Chahd.

## 📋 Description

GESTION-ETUDIANTS est une application console permettant de gérer une liste d'étudiants avec leurs notes, moyennes et mentions. Le système offre une interface utilisateur intuitive pour ajouter, modifier, rechercher et afficher les informations des étudiants.

## ✨ Fonctionnalités

- **Gestion des étudiants** : Ajout, modification et suppression d'étudiants
- **Gestion des notes** : Saisie et calcul automatique des moyennes
- **Système de mentions** : Attribution automatique des mentions selon la moyenne
- **Recherche** : Recherche d'étudiants par nom
- **Persistance des données** : Sauvegarde et chargement automatique des données
- **Interface utilisateur** : Menu interactif et convivial

## 🏗️ Structure du projet

```
GESTION-ETUDIANTS/
├── main.c          # Point d'entrée du programme
├── fonctions.c     # Implémentation des fonctions
├── fonctions.h     # Déclarations des fonctions
├── structs.h       # Définitions des structures de données
├── Makefile        # Fichier de compilation
└── README.md       # Documentation du projet
```

## 📊 Structure des données

### Étudiant
- **Nom** : Chaîne de caractères (30 caractères max)
- **Notes** : Tableau de 5 notes (sur 20)
- **Moyenne** : Calculée automatiquement
- **Mention** : Attribuée automatiquement selon la moyenne

### Système de mentions
- **16-20** : Très Bien
- **14-15.99** : Bien
- **12-13.99** : Assez Bien
- **10-11.99** : Passable
- **0-9.99** : Insuffisant

## 🚀 Installation et compilation

### Prérequis
- Compilateur GCC
- Make (optionnel, pour utiliser le Makefile)

### Compilation avec Makefile
```bash
# Compiler le programme
make

# Compiler et exécuter
make run

# Nettoyer les fichiers de compilation
make clean

# Afficher l'aide
make help
```

### Compilation manuelle
```bash
gcc -Wall -Wextra -std=c99 -g main.c fonctions.c -o gestion_etudiants
```

## 🎮 Utilisation

### Lancement du programme
```bash
./gestion_etudiants
```

### Menu principal
Le programme affiche un menu avec les options suivantes :
1. Ajouter un étudiant
2. Afficher tous les étudiants
3. Rechercher un étudiant
4. Modifier un étudiant
5. Supprimer un étudiant
6. Afficher les statistiques
7. Trier les étudiants
8. Exporter les données
9. Importer des données
0. Quitter

### Sauvegarde automatique
Les données sont automatiquement sauvegardées dans le fichier `etudiants.txt` à la fermeture du programme.

## 📁 Fichiers de données

- **etudiants.txt** : Fichier de sauvegarde des données (créé automatiquement)

## 🛠️ Développement

### Ajout de nouvelles fonctionnalités
1. Déclarer la fonction dans `fonctions.h`
2. Implémenter la fonction dans `fonctions.c`
3. Ajouter l'option dans le menu principal (`main.c`)
4. Gérer le choix dans `gerer_choix()`

### Compilation en mode debug
```bash
make debug
```

## 📝 Auteurs

- **Yassin** - Développeur principal
- **Chahd** - Développeur principal

## 📄 Licence

Ce projet est développé à des fins éducatives.

## 🔧 Dépannage

### Problèmes courants

1. **Erreur de compilation** : Vérifiez que GCC est installé
2. **Fichier non trouvé** : Assurez-vous d'être dans le bon répertoire
3. **Erreur de permissions** : Vérifiez les permissions d'écriture pour la sauvegarde

### Support
Pour toute question ou problème, veuillez contacter sur [contact us](#).

---

**Version** : 1.1  
**Dernière mise à jour** : 2024
