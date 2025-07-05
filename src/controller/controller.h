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
    model_.Translate(x, y, z);
  }
  
  void RotateModel(float x, float y, float z) {
    model_.Rotate(x, y, z);
  }
  
  void ScaleModel(float factor) {
    model_.Scale(factor);
  }

 private:
  Model model_;
};

}  // namespace s21