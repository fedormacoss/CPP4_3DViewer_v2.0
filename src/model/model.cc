#include "model.h"
#include "utility/obj_parser.h"
#include <cmath>

namespace s21 {

// Реализация загрузки модели
bool Model::LoadModel(const std::string& path) {
    file_path_ = path; // Сохраняем путь
    initial_vertices_.clear();
    vertices_.clear();
    indices_.clear();
    
    if (!ObjParser::Parse(path, this)) 
        return false;
    
    // Копируем начальные вершины в текущие
    vertices_ = initial_vertices_;
    // Сбрасываем трансформации
    ResetTransformations();
    return true;
}

void Model::RecalculateVertices() {
    // Начинаем с исходных вершин
    vertices_ = initial_vertices_;

    // Применяем масштабирование
    for (size_t i = 0; i < vertices_.size(); ++i) {
        vertices_[i] *= scale_;
    }

    // Применяем поворот
    const float x_rad = rotate_x_ * M_PI / 180.0f;
    const float y_rad = rotate_y_ * M_PI / 180.0f;
    const float z_rad = rotate_z_ * M_PI / 180.0f;
    
    const float cosX = cos(x_rad), sinX = sin(x_rad);
    const float cosY = cos(y_rad), sinY = sin(y_rad);
    const float cosZ = cos(z_rad), sinZ = sin(z_rad);
    
    for (size_t i = 0; i < vertices_.size(); i += 3) {
        float x = vertices_[i];
        float y = vertices_[i+1];
        float z = vertices_[i+2];
        
        // Вращение вокруг X
        float y1 = y * cosX - z * sinX;
        float z1 = y * sinX + z * cosX;
        y = y1; z = z1;
        
        // Вращение вокруг Y
        float x2 = x * cosY + z * sinY;
        float z2 = -x * sinY + z * cosY;
        x = x2; z = z2;
        
        // Вращение вокруг Z
        float x3 = x * cosZ - y * sinZ;
        float y3 = x * sinZ + y * cosZ;
        x = x3; y = y3;
        
        vertices_[i]   = x;
        vertices_[i+1] = y;
        vertices_[i+2] = z;
    }

    // Применяем перемещение
    for (size_t i = 0; i < vertices_.size(); i += 3) {
        vertices_[i]   += translate_x_;
        vertices_[i+1] += translate_y_;
        vertices_[i+2] += translate_z_;
    }
}

void Model::SetTranslation(float x, float y, float z) {
    translate_x_ = x;
    translate_y_ = y;
    translate_z_ = z;
    RecalculateVertices();
}

void Model::SetRotation(float x_deg, float y_deg, float z_deg) {
    rotate_x_ = x_deg;
    rotate_y_ = y_deg;
    rotate_z_ = z_deg;
    RecalculateVertices();
}

void Model::SetScale(float factor) {
    scale_ = factor;
    RecalculateVertices();
}

void Model::ResetTransformations() {
    translate_x_ = 0.0f;
    translate_y_ = 0.0f;
    translate_z_ = 0.0f;
    rotate_x_ = 0.0f;
    rotate_y_ = 0.0f;
    rotate_z_ = 0.0f;
    scale_ = 1.0f;
    RecalculateVertices();
}


}  // namespace s21