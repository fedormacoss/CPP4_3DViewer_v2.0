#pragma once
#include "../model/model.h"

namespace s21 {

class Controller {
 public:
  Controller() = default;
  ~Controller() = default;
  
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
  Model model_;
};

}  // namespace s21