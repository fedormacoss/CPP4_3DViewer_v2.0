#pragma once
#include <vector>
#include <string>
#include <cmath>
#include "utility/obj_parser.h"

namespace s21 {

class Model {
public:
    Model() = default;
    ~Model() = default;
    
    bool LoadModel(const std::string& path);
    
    const std::vector<float>& vertices() const { return vertices_; }
    const std::vector<unsigned int>& indices() const { return indices_; }
    size_t vertex_count() const { return vertices_.size() / 3; }
    size_t edge_count() const { return indices_.size() / 2; }
    
    void Translate(float x, float y, float z);
    void Rotate(float x_deg, float y_deg, float z_deg);
    void Scale(float factor);

    friend class ObjParser;

private:
    std::vector<float> vertices_;
    std::vector<unsigned int> indices_;
};

}  // namespace s21