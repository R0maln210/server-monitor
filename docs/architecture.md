# Projet Moniteur de serveur

## 1. But du projet

Surveiller en direct l'état d'une machine Linux (processeur, mémoire, disque)
et alerter l'utilisateur quand un seuil est dépassé.
L'agent est écrit en C++ et le serveur en Python (Flask).

## 2. Schéma

Agent C++ --(HTTP, JSON)--> API Flask --> SQLite
Tableau de bord web <--(HTTP, JSON)-- API Flask

## 3. Message JSON envoyé par l'agent

Envoyé toutes les 5 secondes à `POST /api/metrics` :

```json
{"host": "pc-romain", "timestamp": 1796628000, "cpu": 23.5, "memory": 61.2, "disk": 48.0}
```

## 4. Colonnes de la table et leur type

"identifiant" --> INTEGER PRIMARY KEY

"host" --> TEXT,

"timestamp", INTEGER

"cpu", REAL

"memory", REAL

"disk" --> REAL

## 5. Comportement en cas de panne

Si le serveur ne répond pas, l'agent affiche une erreur et réessaie
à l'envoi suivant, jusqu'à ce qu'on l'éteigne.
Les mesures non envoyées sont perdues.
