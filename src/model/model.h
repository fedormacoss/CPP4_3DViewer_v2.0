#pragma once
#include <vector>
#include <string>
#include "utility/obj_parser.h"  // Парсер OBJ-файлов

namespace s21 {

class Model {
public:
    Model() = default;   // Конструктор
    ~Model() = default;  // Деструктор
    
    // Загрузка модели из файла
    bool LoadModel(const std::string& path);
    
    // Геттеры для доступа к данным:
    const std::vector<float>& vertices() const { return vertices_; }         // Вершины
    const std::vector<unsigned int>& indices() const { return indices_; }    // Индексы граней
    size_t vertex_count() const { return vertices_.size() / 3; }             // Количество вершин
    size_t edge_count() const { return indices_.size() / 2; }                // Количество ребер

    friend class ObjParser;  // Дружественный класс для доступа к приватным данным

private:
    std::vector<float> vertices_;         // Хранит координаты вершин (x,y,z)
    std::vector<unsigned int> indices_;   // Хранит индексы для построения линий
};

}  // namespace s21