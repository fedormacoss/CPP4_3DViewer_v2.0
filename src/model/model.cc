#include "model.h"
#include "utility/obj_parser.h"

namespace s21 {

bool Model::LoadModel(const std::string& path) {
    vertices_.clear();
    indices_.clear();
    return ObjParser::Parse(path, this);
}

void Model::Translate(float x, float y, float z) {
    for (size_t i = 0; i < vertices_.size(); i += 3) {
        vertices_[i]   += x;
        vertices_[i+1] += y;
        vertices_[i+2] += z;
    }
}

void Model::Rotate(float x_deg, float y_deg, float z_deg) {
    const float x_rad = x_deg * M_PI / 180.0f;
    const float y_rad = y_deg * M_PI / 180.0f;
    const float z_rad = z_deg * M_PI / 180.0f;
    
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
}

void Model::Scale(float factor) {
    for (size_t i = 0; i < vertices_.size(); ++i) {
        vertices_[i] *= factor;
    }
}

}  // namespace s21