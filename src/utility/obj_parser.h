#pragma once
#include <string>
#include <vector>
#include <sstream>

namespace s21 {
class Model;  // Предварительное объявление

class ObjParser {
public:
    static bool Parse(const std::string& path, Model* model);
    static void ProcessFace(std::istringstream& iss, Model* model);
};

}  // namespace s21