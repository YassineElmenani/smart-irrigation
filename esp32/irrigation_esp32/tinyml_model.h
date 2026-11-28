// ========================================================
// Modèle TinyML généré automatiquement pour l'ESP32
// Algorithme : Arbre de Décision (Decision Tree)
// ========================================================

#ifndef TINYML_MODEL_H
#define TINYML_MODEL_H

inline int predict_irrigation(float soil_moisture, float air_temp, float air_humidity) {
  if (soil_moisture <= 35.83f) {
    if (soil_moisture <= 35.25f) {
      return 1; // Pompe ON (1)
    } else {
      if (air_temp <= 25.59f) {
        return 0; // Pompe OFF (0)
      } else {
        return 1; // Pompe ON (1)
      }
    }
  } else {
    if (soil_moisture <= 50.02f) {
      if (air_temp <= 29.93f) {
        return 0; // Pompe OFF (0)
      } else {
        return 1; // Pompe ON (1)
      }
    } else {
      return 0; // Pompe OFF (0)
    }
  }
}

#endif // TINYML_MODEL_H
