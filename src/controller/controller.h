#pragma once
#include "../model/model.h"  // Подключение модели данных

namespace s21 {

class Controller {
 public:
  Controller() = default;   // Конструктор по умолчанию
  ~Controller() = default;  // Деструктор по умолчанию
  
  // Загрузка 3D-модели из файла
  bool LoadModel(const std::string& path) {
    return model_.LoadModel(path);  // Делегирование запроса к модели
  }
  
  // Геттер для доступа к данным модели
  const Model& model() const { return model_; }

 private:
  Model model_;  // Экземпляр модели для хранения данных
};

}  // namespace s21