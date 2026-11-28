# ESP32 Firmware – Smart Irrigation System

## 1. Présentation

Cette partie du projet **Smart Irrigation – TinyML and IoT** concerne le développement du firmware embarqué sur ESP32.

L'objectif est de réaliser un système d'irrigation intelligent capable de :
- Lire les données des capteurs.
- Prendre une décision localement à l'aide d'un modèle TinyML.
- Commander automatiquement une pompe à eau via un relais.
- Envoyer les données vers le backend FastAPI via Wi-Fi et HTTP POST.

**Principe de fonctionnement :**

Capteurs → ESP32 → Prédiction TinyML → Commande du relais → Pompe

En parallèle, l'ESP32 transmet les données au backend pour la supervision.

## 2. Matériel utilisé

| Composant | Rôle |
|---|---|
| ESP32 Dev Module | Unité de traitement et de contrôle |
| Capteur capacitif d'humidité du sol | Mesure l'humidité du sol |
| DHT11 | Mesure la température et l'humidité de l'air |
| Relais 5V | Commande de la pompe |
| Mini pompe DC 5V | Irrigation |
| Alimentation 5V | Alimentation du système |

## 3. Structure du dossier

```text
esp32/
└── irrigation_esp32/
    ├── irrigation_esp32.ino
    ├── config.h
    ├── sensors.h
    ├── tinyml_model.h
    └── backend_client.h
```

| Fichier | Responsabilité |
|---|---|
| `irrigation_esp32.ino` | Programme principal |
| `config.h` | Configuration des broches et paramètres |
| `sensors.h` | Lecture et traitement des capteurs |
| `tinyml_model.h` | Modèle de prédiction TinyML |
| `backend_client.h` | Communication HTTP avec le backend |

## 4. Configuration actuelle des broches

| Composant | Broche ESP32 |
|---|---|
| DHT11 – DATA | GPIO 4 |
| Capteur sol – AO | GPIO 34 |
| Relais – IN | GPIO 23 |

## 5. Travail réalisé

### Tests matériels effectués

- [x] Test de l'ESP32 et téléversement du programme.
- [x] Test du capteur capacitif d'humidité du sol.
- [x] Test du capteur DHT11.
- [x] Test simultané des deux capteurs.
- [x] Test du relais avec les commandes ON/OFF.

### Modèle TinyML

Le fichier `tinyml_model.h` a été ajouté au projet.

Il contient un arbre de décision permettant de prédire si l'irrigation est nécessaire.

- `1` : Irrigation nécessaire.
- `0` : Pas d'irrigation.

Le modèle est présent, mais son intégration dans le programme principal reste à réaliser.

## 6. Travail restant

### A. Montage matériel
- [ ] Finaliser le montage de la mini pompe avec le relais.
- [ ] Vérifier l'alimentation 5V de la pompe.
- [ ] Tester la commande de la pompe depuis l'ESP32.

### B. Développement du firmware
- [ ] Organiser les paramètres dans `config.h`.
- [ ] Développer les fonctions de lecture des capteurs dans `sensors.h`.
- [ ] Calibrer le capteur du sol et convertir les valeurs brutes en pourcentage.
- [ ] Intégrer le modèle TinyML dans le programme principal.
- [ ] Commander automatiquement le relais selon la prédiction.
- [ ] Vérifier le fonctionnement local sans connexion Wi-Fi.

### C. Communication avec le backend
- [ ] Implémenter la connexion Wi-Fi.
- [ ] Développer `backend_client.h`.
- [ ] Envoyer les données avec HTTP POST vers `/api/telemetry`.
- [ ] Tester la communication avec le backend FastAPI.

## 7. Communication avec le backend

L'ESP32 devra envoyer les informations suivantes :

- `device_id`
- `soil_moisture`
- `temperature`
- `air_humidity`
- `prediction`
- `pump_status`

Endpoint :

```http
POST /api/telemetry
Content-Type: application/json
```

L'adresse IP du PC hébergeant le backend sera configurée avant le test.

## 8. Principe important

La décision d'irrigation et la commande de la pompe doivent fonctionner localement sur l'ESP32.

La connexion Wi-Fi sert uniquement à transmettre les données au backend. Une indisponibilité du réseau ne doit donc pas empêcher le fonctionnement local du système.

---

**État actuel :** Structure initiale du firmware créée, tests des capteurs et du relais réalisés. L'intégration complète du système reste en cours.