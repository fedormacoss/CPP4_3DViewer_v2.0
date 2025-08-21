#pragma once
#include <vector>
#include <string>
#include "utility/obj_parser.h"  // Парсер OBJ-файлов
#include <cmath>
namespace s21 {

class Model {
public:
    Model() = default;
    ~Model() = default;
    
    bool LoadModel(const std::string& path);
    
    // Убрать дубликаты! Оставить только одну копию этих методов:
    const std::vector<float>& vertices() const { return vertices_; }
    size_t vertex_count() const { return vertices_.size() / 3; }
    size_t edge_count() const { return indices_.size() / 2; }
    
    void SetTranslation(float x, float y, float z);
    void SetRotation(float x_deg, float y_deg, float z_deg);
    void SetScale(float factor);
    void ResetTransformations();
    void add_index(unsigned int index) {
    indices_.push_back(index);
}
    const std::vector<float>& initial_vertices() const { return initial_vertices_; }
    const std::vector<unsigned int>& indices() const { return indices_; }
    void set_initial_vertices(const std::vector<float>& vertices) { initial_vertices_ = vertices;}
    friend class ObjParser;
     friend class ObjParserTest;

private:
    std::vector<float> initial_vertices_; // Исходные вершины из файла
    std::vector<float> vertices_;         // Трансформированные вершины
    std::vector<unsigned int> indices_;
    std::string file_path_; 

    // Параметры трансформаций
    float translate_x_ = 0.0f;
    float translate_y_ = 0.0f;
    float translate_z_ = 0.0f;
    float rotate_x_ = 0.0f;
    float rotate_y_ = 0.0f;
    float rotate_z_ = 0.0f;
    float scale_ = 1.0f;

    void RecalculateVertices(); // Пересчитывает вершины на основе текущих трансформаций
};


}  // namespace s21