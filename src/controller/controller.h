#pragma once
#include "../model/model.h"  // Подключение модели данных

namespace s21 {

class Controller {
 public:
  Controller() = default;   // Конструктор по умолчанию
  ~Controller() = default;  // Деструктор по умолчанию
  
  bool LoadModel(const std::string& path) {
    return model_.LoadModel(path);
  }
  
  const Model& model() const { return model_; }
  
  void TranslateModel(float x, float y, float z) {
    model_.SetTranslation(x, y, z);
  }
  
  void RotateModel(float x, float y, float z) {
    model_.SetRotation(x, y, z);
  }
  
  void ScaleModel(float factor) {
    model_.SetScale(factor);
  }
  
  void ResetTransformations() {
    model_.ResetTransformations();
  }


 private:
  Model model_;  // Экземпляр модели для хранения данных
};

}  // namespace s21