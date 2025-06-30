#include "model.h"
#include "utility/obj_parser.h"

namespace s21 {

// Реализация загрузки модели
bool Model::LoadModel(const std::string& path) {
    vertices_.clear();  // Очистка предыдущих данных
    indices_.clear();
    return ObjParser::Parse(path, this);  // Запуск парсинга файла
}

}  // namespace s21